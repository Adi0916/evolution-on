/* Evolution On plugin
 *  Copyright (C) 2008-2012 Lucian Langa <cooly@gnome.eu.org>
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <gtk/gtk.h>
#include <glib/gi18n.h>

#if EVOLUTION_VERSION < 30704
#include <e-util/e-config.h>
#include <e-util/e-plugin.h>
#include <e-util/e-icon-factory.h>
#else
#include <e-util/e-util.h>
#endif

#include <shell/e-shell.h>
#include <shell/e-shell-view.h>
#include <shell/e-shell-window.h>

#if EVOLUTION_VERSION < 31192
#include <libemail-engine/e-mail-folder-utils.h>
#include <libemail-engine/mail-ops.h>
#else
#include <libemail-engine/libemail-engine.h>
#endif

#include <mail/em-event.h>
#include <mail/e-mail-backend.h>
#include <mail/em-folder-tree.h>

#include "on_icon.h"
#include "on_mail_state.h"
#include "on_properties.h"

static gboolean startup_visibility_handled = FALSE;
static struct OnIcon on_icon = ONICON_NEW;
static struct OnMailState mail_state = { 0 };

static void
clear_mail_status(void)
{
	on_mail_state_clear(&mail_state);
	on_icon_set_status(&on_icon, FALSE);
}

static void
set_window_visible(gboolean visible)
{
	if (visible) {
		gtk_widget_show(GTK_WIDGET(on_icon.evo_window));
		gtk_window_present(GTK_WINDOW(on_icon.evo_window));
	} else {
		gtk_widget_hide(GTK_WIDGET(on_icon.evo_window));
	}

	on_icon_sync_indicator(&on_icon, visible);
}

static void
select_notified_folder(void)
{
	EShellView *shell_view;
	EShellSidebar *sidebar;
	EMFolderTree *folder_tree = NULL;

	if (!mail_state.folder_uri)
		return;

	shell_view = e_shell_window_get_shell_view(on_icon.evo_window, "mail");
	if (!shell_view)
		return;

	sidebar = e_shell_view_get_shell_sidebar(shell_view);
	g_object_get(sidebar, "folder-tree", &folder_tree, NULL);
	if (folder_tree) {
		em_folder_tree_set_selected(folder_tree, mail_state.folder_uri, FALSE);
		g_object_unref(folder_tree);
	}
}

static void
toggle_window(void)
{
	gboolean show = !gtk_widget_get_visible(GTK_WIDGET(on_icon.evo_window));

	set_window_visible(show);
	if (show)
		select_notified_folder();
	clear_mail_status();
}

static void
do_quit(GtkMenuItem *item, gpointer user_data)
{
	e_shell_quit(e_shell_get_default(), E_SHELL_QUIT_ACTION);
}

static void
do_properties(GtkMenuItem *item, gpointer user_data)
{
	GtkWidget *dialog;
	GtkWidget *content_area;
	GtkWidget *settings = evolution_on_settings_create_widget();

	dialog = gtk_dialog_new_with_buttons(
		_("Evolution On Preferences"),
		NULL,
		GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
		_("Close"), GTK_RESPONSE_CLOSE,
		NULL);
	content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
	gtk_container_set_border_width(GTK_CONTAINER(content_area), 12);
	gtk_container_add(GTK_CONTAINER(content_area), settings);
	gtk_widget_show(settings);
	g_signal_connect_swapped(
		dialog, "response", G_CALLBACK(gtk_widget_destroy), dialog);
	gtk_widget_show(dialog);
}

static void
set_new_mail_status(EMEventTargetFolder *target)
{
	if (on_mail_state_set_new(
			&mail_state, target->folder_name, target->new))
		on_icon_set_status(&on_icon, TRUE);
}

void
org_gnome_evolution_on_folder_changed(EPlugin *plugin,
		EMEventTargetFolder *target)
{
	set_new_mail_status(target);
}

void
org_gnome_mail_read_notify(EPlugin *plugin, EMEventTargetMessage *target)
{
	CamelMessageInfo *info;

	if (!on_mail_state_has_unread(&mail_state))
		return;

	info = camel_folder_get_message_info(target->folder, target->uid);
	if (info) {
		guint flags = camel_message_info_get_flags(info);

		if (on_mail_state_mark_read(
				&mail_state, !(flags & CAMEL_MESSAGE_SEEN))) {
			on_icon_set_status(&on_icon, FALSE);
		}

#if EVOLUTION_VERSION < 31192
		camel_folder_free_message_info(target->folder, info);
#else
		g_clear_object(&info);
#endif
	}
}

static void
shown_window_cb(GtkWidget *widget, gpointer user_data)
{
	if (!startup_visibility_handled) {
		startup_visibility_handled = TRUE;
		if (evolution_on_setting_enabled(TRAY_SCHEMA, CONF_KEY_HIDDEN_ON_STARTUP))
			set_window_visible(FALSE);
		else
			on_icon_sync_indicator(&on_icon, TRUE);
	} else {
		on_icon_sync_indicator(&on_icon, TRUE);
	}
}

static gboolean
window_state_event(GtkWidget *widget, GdkEventWindowState *event)
{
	if (evolution_on_setting_enabled(TRAY_SCHEMA, CONF_KEY_HIDE_ON_MINIMIZE)
			&& (event->changed_mask & GDK_WINDOW_STATE_ICONIFIED)
			&& (event->new_window_state & GDK_WINDOW_STATE_ICONIFIED)) {
		set_window_visible(FALSE);
		clear_mail_status();
	}

	return FALSE;
}

static gboolean
on_quit_requested(EShell *shell, EShellQuitReason reason, gpointer user_data)
{
	if (reason == E_SHELL_QUIT_LAST_WINDOW
			&& evolution_on_setting_enabled(TRAY_SCHEMA, CONF_KEY_HIDE_ON_CLOSE)) {
		e_shell_cancel_quit(shell);
		set_window_visible(FALSE);
		clear_mail_status();
	}

	return TRUE;
}

gboolean
e_plugin_ui_init(GtkUIManager *ui_manager, EShellView *shell_view)
{
	bindtextdomain(GETTEXT_PACKAGE, LOCALEDIR);
	bind_textdomain_codeset(GETTEXT_PACKAGE, "UTF-8");
	textdomain(GETTEXT_PACKAGE);

	on_icon.evo_window = e_shell_view_get_shell_window(shell_view);

	g_signal_connect(
		on_icon.evo_window, "show", G_CALLBACK(shown_window_cb), NULL);
	g_signal_connect(
		on_icon.evo_window, "window-state-event",
		G_CALLBACK(window_state_event), NULL);
	g_signal_connect(
		e_shell_get_default(), "quit-requested",
		G_CALLBACK(on_quit_requested), NULL);

	if (!on_icon.quit_func)
		on_icon_create(&on_icon, do_properties, do_quit, toggle_window);

	return TRUE;
}

GtkWidget *
e_plugin_lib_get_configure_widget(EPlugin *epl)
{
	return evolution_on_settings_create_widget();
}
