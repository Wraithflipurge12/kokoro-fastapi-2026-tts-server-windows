project('kokoro_fastapi_2026', 'c', version : '0.11.0', default_options : ['c_std=c11', 'warning_level=2'])

c = meson.get_compiler('c')
deps = [dependency('dl'), dependency('m')]

executable('kokoro_fastapi_2026', 'bin/main.c', 'src/events.c', 'src/options.c', 'src/input.c', dependencies : deps, install : true)
