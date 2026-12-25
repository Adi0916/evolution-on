plugin_dependencies = evolution_deps + [appindicator_dep]
if libnotify_dep.found()
  plugin_dependencies += [libnotify_dep]
endif

shared_module(
  'org-gnome-evolution-on',
  'tray.c',
  'on_icon.c',
  'on_properties.c',
  include_directories: include_directories('..'),
  dependencies: plugin_dependencies,
  c_args: ['-DHAVE_CONFIG_H'],
  install: true,
  install_dir: plugin_install_dir,
)
