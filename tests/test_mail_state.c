#include <glib.h>

#include "on_mail_state.h"

static void
test_new_mail_sets_status(void)
{
	struct OnMailState state = { 0 };

	g_assert_true(on_mail_state_set_new(&state, "folder://inbox", 2));
	g_assert_true(on_mail_state_has_unread(&state));
	g_assert_cmpint(g_atomic_int_get(&state.unread_count), ==, 2);
	g_assert_cmpstr(state.folder_uri, ==, "folder://inbox");

	on_mail_state_clear(&state);
}

static void
test_zero_new_mail_preserves_status(void)
{
	struct OnMailState state = { 0 };

	g_assert_true(on_mail_state_set_new(&state, "folder://inbox", 1));
	g_assert_false(on_mail_state_set_new(&state, "folder://archive", 0));
	g_assert_cmpint(g_atomic_int_get(&state.unread_count), ==, 1);
	g_assert_cmpstr(state.folder_uri, ==, "folder://inbox");

	on_mail_state_clear(&state);
}

static void
test_read_unread_messages_decrements_status(void)
{
	struct OnMailState state = { 0 };

	g_assert_true(on_mail_state_set_new(&state, "folder://inbox", 2));
	g_assert_false(on_mail_state_mark_read(&state, TRUE));
	g_assert_cmpint(g_atomic_int_get(&state.unread_count), ==, 1);
	g_assert_true(on_mail_state_has_unread(&state));

	on_mail_state_clear(&state);
}

static void
test_read_already_read_message_preserves_status(void)
{
	struct OnMailState state = { 0 };

	g_assert_true(on_mail_state_set_new(&state, "folder://inbox", 1));
	g_assert_false(on_mail_state_mark_read(&state, FALSE));
	g_assert_cmpint(g_atomic_int_get(&state.unread_count), ==, 1);

	on_mail_state_clear(&state);
}

static void
test_read_last_unread_message_clears_status(void)
{
	struct OnMailState state = { 0 };

	g_assert_true(on_mail_state_set_new(&state, "folder://inbox", 1));
	g_assert_true(on_mail_state_mark_read(&state, TRUE));
	g_assert_cmpint(g_atomic_int_get(&state.unread_count), ==, 0);
	g_assert_false(on_mail_state_has_unread(&state));

	on_mail_state_clear(&state);
}

int
main(int argc, char **argv)
{
	g_test_init(&argc, &argv, NULL);

	g_test_add_func("/mail-state/new-mail-sets-status",
		test_new_mail_sets_status);
	g_test_add_func("/mail-state/zero-new-mail-preserves-status",
		test_zero_new_mail_preserves_status);
	g_test_add_func("/mail-state/read-unread-decrements-status",
		test_read_unread_messages_decrements_status);
	g_test_add_func("/mail-state/read-already-read-preserves-status",
		test_read_already_read_message_preserves_status);
	g_test_add_func("/mail-state/read-last-unread-clears-status",
		test_read_last_unread_message_clears_status);

	return g_test_run();
}
