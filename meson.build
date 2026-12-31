project('framepack_2026', 'c', version : 'F1', default_options : ['c_std=c11', 'warning_level=2'])

c = meson.get_compiler('c')
deps = [dependency('m')]

executable('framepack_2026', 'bin/main.c', 'src/events.c', 'src/options.c', 'src/input.c', dependencies : deps, install : true)
