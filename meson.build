project(
  'evolution-on',
  'c',
  version: '3.18.2',
  meson_version: '>=0.60.0',
)

gtk_dep = dependency('gtk+-3.0', version: '>=3.6.0')

evolution_shell_packages = [
  'evolution-shell-3.0',
  'evolution-shell',
  'evolution-shell-2.12',
  'evolution-shell-2.11',
  'evolution-shell-2.10',
  'evolution-shell-2.8',
  'evolution-shell-2.6',
  'evolution-shell-2.4',
]
evolution_shell_found = false
foreach package_name : evolution_shell_packages
  candidate = dependency(package_name, required: false)
  if candidate.found()
    evolution_shell_dep = candidate
    evolution_shell_package = package_name
    evolution_shell_found = true
    break
  endif
endforeach

if not evolution_shell_found
  error('Evolution development files not found')
endif

evolution_version = evolution_shell_dep.version()
if not evolution_version.version_compare('>=3.6.4')
  error('Evolution >= 3.6.4 is required')
endif

evolution_version_parts = evolution_version.split('.')
evolution_major = evolution_version_parts[0].to_int()
evolution_minor = evolution_version_parts[1].to_int()
evolution_micro = 0
if evolution_version_parts.length() > 2
  evolution_micro = evolution_version_parts[2].to_int()
endif
evolution_version_int = evolution_major * 10000 + evolution_minor * 100 + evolution_micro

evolution_exec_version = evolution_shell_dep.get_variable(
  pkgconfig: 'execversion',
  default_value: evolution_version,
)

evolution_deps = [gtk_dep, evolution_shell_dep]
if not evolution_version.version_compare('>=3.11.91')
  evolution_plugin_package = evolution_shell_package.replace(
    'evolution-shell',
    'evolution-plugin',
  )
  evolution_plugin_dep = dependency(evolution_plugin_package, version: '>=3.6.4')
  evolution_deps += [evolution_plugin_dep]
  plugin_install_dir = evolution_plugin_dep.get_variable(
    pkgconfig: 'plugindir',
    default_value: '',
  )
else
  plugin_install_dir = evolution_shell_dep.get_variable(
    pkgconfig: 'plugindir',
    default_value: '',
  )
  if plugin_install_dir == ''
    evolution_privlib_dir = evolution_shell_dep.get_variable(
      pkgconfig: 'privlibdir',
      default_value: '',
    )
    if evolution_privlib_dir == ''
      error('Evolution plugin installation directory not found')
    endif
    plugin_install_dir = join_paths(evolution_privlib_dir, 'plugins')
  endif
endif

if plugin_install_dir == ''
  error('Evolution plugin installation directory not found')
endif

appindicator_dep = dependency('appindicator3-0.1', required: false)
appindicator_uses_ayatana = false
if not appindicator_dep.found()
  appindicator_dep = dependency('ayatana-appindicator3-0.1', required: false)
  appindicator_uses_ayatana = appindicator_dep.found()
endif
if not appindicator_dep.found()
  error('AppIndicator development files not found')
endif

libnotify_dep = dependency('libnotify', version: '>=0.5.1', required: false)
libnotify_version_int = 0
if libnotify_dep.found()
  libnotify_parts = libnotify_dep.version().split('.')
  libnotify_major = libnotify_parts[0].to_int()
  libnotify_minor = libnotify_parts[1].to_int()
  libnotify_micro = 0
  if libnotify_parts.length() > 2
    libnotify_micro = libnotify_parts[2].to_int()
  endif
  libnotify_version_int = libnotify_major * 1000000 + libnotify_minor * 1000 + libnotify_micro
endif

config = configuration_data()
config.set_quoted('GETTEXT_PACKAGE', 'evolution-on')
config.set_quoted(
  'LOCALEDIR',
  join_paths(get_option('prefix'), get_option('localedir')),
)
config.set('EVOLUTION_VERSION', evolution_version_int)
config.set_quoted('EVOLUTION_VERSION_STRING', evolution_exec_version)
config.set('LIBNOTIFY_VERSION', libnotify_version_int)
config.set('HAVE_LIBAPPINDICATOR', 1)
if appindicator_uses_ayatana
  config.set('HAVE_AYATANA_APPINDICATOR', 1)
endif
if libnotify_dep.found()
  config.set('HAVE_LIBNOTIFY', 1)
endif

configure_file(
  output: 'config.h',
  configuration: config,
)

subdir('src')

plugin_config = configuration_data()
plugin_config.set('PLUGIN_INSTALL_DIR', plugin_install_dir)
plugin_config.set('GETTEXT_PACKAGE', 'evolution-on')
plugin_config.set(
  'LOCALEDIR',
  join_paths(get_option('prefix'), get_option('localedir')),
)
configure_file(
  input: 'data/org-gnome-evolution-on.eplug.xml',
  output: 'org-gnome-evolution-on.eplug',
  configuration: plugin_config,
  install_dir: plugin_install_dir,
)

subdir('data')
subdir('po')

gnome = import('gnome')
gnome.post_install(glib_compile_schemas: true)


