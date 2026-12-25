shared_module(
  'org-gnome-evolution-on',
  'tray.c',
  'on_icon.c',
  'on_mail_state.c',
  'on_properties.c',
  include_directories: include_directories('..'),
  dependencies: evolution_deps + [appindicator_dep],
  c_args: ['-DHAVE_CONFIG_H'],
  install: true,
  install_dir: plugin_install_dir,
)
