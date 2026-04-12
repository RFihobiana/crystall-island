project('Crystall Island', 'cpp', default_options: ['cpp_std=c++20'])

sources = files(
    'src/main.cpp',
    'src/Game.cpp',
)

executable(
    'crystall_island',
    sources,
    include_directories: include_directories('include'), 
    dependencies: [
        dependency('sfml-all', required: true),
        dependency('tmxlite', required: true),
    ]
)
