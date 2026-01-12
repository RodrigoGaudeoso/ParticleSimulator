find_package(raylib CONFIG REQUIRED)

add_executable(ParticleSimulator
    "ParticleSimulator.cpp" 
    "Particle.h"  "main.cpp")

target_link_libraries(ParticleSimulator PRIVATE raylib)

if (MSVC)
    target_compile_options(ParticleSimulator PRIVATE /W4 /permissive-)
endif()
