glib_dep = dependency('glib-2.0')

test_mail_state = executable(
  'test-mail-state',
  'test_mail_state.c',
  '../src/on_mail_state.c',
  include_directories: include_directories('../src'),
  dependencies: glib_dep,
)

test('mail-state', test_mail_state)
