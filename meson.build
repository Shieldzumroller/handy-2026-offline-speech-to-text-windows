project('handy_2026', 'c', version : '0.10.3', default_options : ['c_std=c11', 'warning_level=3'])

c = meson.get_compiler('c')
deps = [dependency('dl'), dependency('threads')]

executable('handy_2026', 'bin/main.c', 'src/input.c', dependencies : deps, install : true)
