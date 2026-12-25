AM_CPPFLAGS =                                                   \
	-I$(EVOLUTION_SOURCE)                           	\
	-I$(top_srcdir)                                 	\
	-I$(top_srcdir)/incl                            	\
	-DGETTEXT_PACKAGE="\"$(GETTEXT_PACKAGE)\""      	\
	-DLOCALEDIR="\"$(LOCALEDIR)\""                  	\
	-DEVOLUTION_VERSION_STRING=\"$(EVOLUTION_EXEC_VERSION)\"\
	-DEVOLUTION_VERSION=$(evolution_version_int)            \
	-DEVOLUTION_GLADEDIR=\""$(gladedir)"\"                  \
	-DEVOLUTION_ICONDIR=\""$(ICON_DIR)"\"                   \
	-DLIBNOTIFY_VERSION=$(LIBNOTIFY_VERSION)		\
	$(TRAY_EPLUGIN_CFLAGS)					\
	$(LIBNOTIFY_CFLAGS)					\
	$(GTKHTML_EDITOR_CFLAGS)

plugindir = $(PLUGIN_INSTALL_DIR)
plugin_LTLIBRARIES = liborg-gnome-evolution-on.la

liborg_gnome_evolution_on_la_SOURCES = \
	tray.c \
	on_icon.c \
	on_properties.c
liborg_gnome_evolution_on_la_CFLAGS=$(libappindicator_CFLAGS)
liborg_gnome_evolution_on_la_LIBADD = $(LIBNOTIFY_LIBS) $(libappindicator_LIBS)
liborg_gnome_evolution_on_la_LDFLAGS = -module -avoid-version -rpath $(PLUGIN_INSTALL_DIR)

EXTRA_DIST = \
	$(top_srcdir)/incl/on_icon.h \
	$(top_srcdir)/incl/on_properties.h
