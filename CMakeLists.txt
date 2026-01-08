include_directories(
    src/Angajati
    src/Electrocasnice
    src/Service
    src/misc
)

file(GLOB surse
    "main.cpp"
    "src/Angajati/*.cpp"
    "src/Electrocasnice/*.cpp"
    "src/Service/*.cpp"
)

add_executable (app ${surse})