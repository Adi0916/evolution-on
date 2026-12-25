#ifndef EVOLUTION_ON_ON_MAIL_STATE_H
#define EVOLUTION_ON_ON_MAIL_STATE_H

#include <glib.h>

struct OnMailState {
	gchar *folder_uri;
	gint unread_count;
};

void on_mail_state_clear(struct OnMailState *state);
gboolean on_mail_state_set_new(
	struct OnMailState *state, const gchar *folder_uri, gint new_count);
gboolean on_mail_state_mark_read(
	struct OnMailState *state, gboolean message_was_unread);
gboolean on_mail_state_has_unread(struct OnMailState *state);

#endif
