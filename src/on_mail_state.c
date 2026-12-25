#include "on_mail_state.h"

void
on_mail_state_clear(struct OnMailState *state)
{
	g_clear_pointer(&state->folder_uri, g_free);
	g_atomic_int_set(&state->unread_count, 0);
}

gboolean
on_mail_state_set_new(
	struct OnMailState *state, const gchar *folder_uri, gint new_count)
{
	if (new_count <= 0)
		return FALSE;

	g_free(state->folder_uri);
	state->folder_uri = g_strdup(folder_uri);
	g_atomic_int_set(&state->unread_count, new_count);
	return TRUE;
}

gboolean
on_mail_state_mark_read(
	struct OnMailState *state, gboolean message_was_unread)
{
	gint count;

	if (!message_was_unread)
		return FALSE;

	while ((count = g_atomic_int_get(&state->unread_count)) > 0) {
		if (g_atomic_int_compare_and_exchange(
				&state->unread_count, count, count - 1))
			return count == 1;
	}

	return FALSE;
}

gboolean
on_mail_state_has_unread(struct OnMailState *state)
{
	return g_atomic_int_get(&state->unread_count) > 0;
}
