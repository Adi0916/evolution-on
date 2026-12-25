schema_file = 'org.gnome.evolution.plugin.evolution-on.gschema.xml'

install_data(
  schema_file,
  install_dir: join_paths(get_option('datadir'), 'glib-2.0', 'schemas'),
)

gnome = import('gnome')
gnome.compile_schemas(
  depend_files: schema_file,
  build_by_default: true,
)

install_data(
  'evolution-on.convert',
  install_dir: join_paths(get_option('datadir'), 'GConf', 'gsettings'),
)
