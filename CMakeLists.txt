# saintseiya: el ejecutable nativo (docs/ARCHITECTURE_NATIVE.md).
#   cmake -S . -B build/native -G Ninja -DCMAKE_CXX_COMPILER=clang++ && cmake --build build/native && ctest --test-dir build/native
# Opcionales (sin ellos se compilan solo las bibliotecas y sus pruebas):
#   -DSDL3_DIR=<...>/lib/cmake/SDL3   plataforma y visor (tools/setup/fetch_sdl3.py lo baja a build/sdl3)
#   -DSS_RUNTIME=<carpeta de ps2-native-recomp ya compilada con tools/run/ss-port.sh>   el juego completo
cmake_minimum_required(VERSION 3.24)
project(saintseiya CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()
add_compile_options(-Wall -Wextra)
if(MINGW)
    add_link_options(-static-libgcc -static-libstdc++)  # el juego no pide DLL del compilador
endif()

# --- assets: solo C++20 estandar -------------------------------------------------------------------------------------------------
file(STRINGS config/manifest.sha256 hashes)
set(KNOWN_FILES "")
foreach(line IN LISTS hashes)
    if(line MATCHES "^([0-9a-f]+)  (.+)$")
        string(APPEND KNOWN_FILES "        {\"${CMAKE_MATCH_2}\", \"${CMAKE_MATCH_1}\"},\n")
    endif()
endforeach()
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS config/manifest.sha256)
configure_file(src/assets/known_disc.cpp.in known_disc.cpp @ONLY)
add_library(ss_assets STATIC src/assets/iso9660.cpp src/assets/afs.cpp src/assets/cmps.cpp src/assets/install.cpp src/assets/asset_disc.cpp ${CMAKE_CURRENT_BINARY_DIR}/known_disc.cpp)
target_include_directories(ss_assets PUBLIC src)
add_executable(ss_assets_cli src/assets/cli.cpp)
target_link_libraries(ss_assets_cli PRIVATE ss_assets)

enable_testing()
add_executable(ss_assets_test tests/native/assets_test.cpp)
target_link_libraries(ss_assets_test PRIVATE ss_assets)
add_test(NAME assets COMMAND ss_assets_test ${CMAKE_CURRENT_BINARY_DIR}/assets_test)

# --- mods: la cascada mods/ -> assets/ y la plantilla para armar uno. Solo C++20 estandar ------------------------------------------
find_package(Threads REQUIRED)
add_library(ss_mods STATIC src/mods/image.cpp src/mods/adx.cpp src/mods/cascade.cpp)
target_link_libraries(ss_mods PUBLIC ss_assets Threads::Threads)
add_executable(ss_mods_cli src/mods/cli.cpp)
target_link_libraries(ss_mods_cli PRIVATE ss_mods)
add_executable(ss_mods_test tests/native/mods_test.cpp)
target_link_libraries(ss_mods_test PRIVATE ss_mods)
add_test(NAME mods COMMAND ss_mods_test ${CMAKE_CURRENT_BINARY_DIR}/mods_test)

# --- interp: solo C++20 estandar -------------------------------------------------------------------------------------------------
add_library(ss_interp STATIC src/interp/math.cpp src/interp/snapshot.cpp src/interp/timeline.cpp src/interp/recording.cpp)
target_include_directories(ss_interp PUBLIC src)
add_executable(ss_interp_test tests/native/interp_test.cpp)
target_link_libraries(ss_interp_test PRIVATE ss_interp)
add_test(NAME interp COMMAND ss_interp_test ${CMAKE_CURRENT_BINARY_DIR}/interp_test.txt)

# --- net: C++20 y los sockets del sistema ------------------------------------------------------------------------------------------
add_library(ss_net STATIC src/net/socket.cpp src/net/session.cpp src/net/code.cpp src/net/stun.cpp src/net/lobby.cpp)
target_include_directories(ss_net PUBLIC src)
if(WIN32)
    target_link_libraries(ss_net PUBLIC ws2_32)
endif()
add_executable(ss_net_test tests/native/net_test.cpp)
target_link_libraries(ss_net_test PRIVATE ss_net)
add_test(NAME net COMMAND ss_net_test)

# La regla de los sprites en pantalla ancha, sin el juego
add_executable(ss_aspect_test tests/native/aspect_test.cpp)
add_test(NAME aspect COMMAND ss_aspect_test)

# Las placas de la opcion ONLINE: solo que rechacen archivos que no son
add_executable(ss_online_test tests/native/online_test.cpp src/online/art.cpp)
target_link_libraries(ss_online_test PRIVATE ss_assets)
add_test(NAME online COMMAND ss_online_test)

# --- platform: el unico que incluye SDL ------------------------------------------------------------------------------------------
if(NOT SDL3_DIR AND EXISTS "${CMAKE_SOURCE_DIR}/build/sdl3/lib/cmake/SDL3")
    set(SDL3_DIR "${CMAKE_SOURCE_DIR}/build/sdl3/lib/cmake/SDL3" CACHE PATH "carpeta de SDL3Config.cmake" FORCE)
endif()
find_package(SDL3 3.2 CONFIG QUIET)
if(NOT SDL3_FOUND)
    message(STATUS "SDL3 no esta: se compilan solo assets e interp (Windows: python tools/setup/fetch_sdl3.py)")
    return()
endif()
add_library(ss_platform STATIC src/platform/platform.cpp src/platform/gpu_sdl.cpp src/platform/gpu_gl.cpp src/platform/main.cpp)
target_include_directories(ss_platform PUBLIC src)
target_link_libraries(ss_platform PUBLIC SDL3::SDL3)
if(WIN32)
    add_custom_target(ss_sdl3_dll ALL COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL3::SDL3> ${CMAKE_CURRENT_BINARY_DIR})
endif()

add_executable(ss_platform_test tests/native/platform_test.cpp src/app/settings.cpp)
target_link_libraries(ss_platform_test PRIVATE ss_platform ss_mods)
add_test(NAME platform COMMAND ss_platform_test)

add_executable(saintseiya_viewer src/app/viewer.cpp)
target_link_libraries(saintseiya_viewer PRIVATE ss_platform ss_interp)
set_target_properties(saintseiya_viewer PROPERTIES WIN32_EXECUTABLE ON)

# --- el juego: bibliotecas que deja tools/run/ss-port.sh -------------------------------------------------------------------------
set(SS_RUNTIME "" CACHE PATH "carpeta de ps2-native-recomp con el juego ya compilado")
if(NOT SS_RUNTIME)
    message(STATUS "SS_RUNTIME no esta: no se compila saintseiya, solo el visor")
    return()
endif()
file(GLOB runtime_library "${SS_RUNTIME}/build/runtime-native-*/libps2runtime.a")
set(game_library "${SS_RUNTIME}/build/native-saintseiya/libps2game.a")
# Las texturas HD de los mods: la parte del runtime que lee el PNG, sin GPU
add_executable(ss_texture_mods_test tests/native/texture_mods_test.cpp "${SS_RUNTIME}/runtime/src/texture_mods.cpp")
target_include_directories(ss_texture_mods_test SYSTEM PRIVATE "${SS_RUNTIME}/runtime/include")
target_link_libraries(ss_texture_mods_test PRIVATE ss_mods)
add_test(NAME texture_mods COMMAND ss_texture_mods_test ${CMAKE_CURRENT_BINARY_DIR}/texture_mods_test)
list(LENGTH runtime_library found)
if(NOT found EQUAL 1 OR NOT EXISTS "${game_library}")
    message(FATAL_ERROR "SS_RUNTIME: hace falta un solo build/runtime-native-*/libps2runtime.a (hay ${found}) y build/native-saintseiya/libps2game.a")
endif()
add_executable(saintseiya src/app/main.cpp src/app/vu1_bench.cpp src/app/mods_host.cpp src/app/setup.cpp src/app/settings.cpp src/online/art.cpp src/online/play.cpp src/online/process.cpp)
set_target_properties(saintseiya PROPERTIES WIN32_EXECUTABLE ON CXX_EXTENSIONS ON)
# Las mismas opciones con las que se compilo el juego (scripts/cxx.sh elige AVX2 segun la PC): sus encabezados tienen codigo en linea.
load_cache("${SS_RUNTIME}/build/native-saintseiya" READ_WITH_PREFIX game_ CMAKE_CXX_FLAGS)
separate_arguments(game_flags NATIVE_COMMAND "${game_CMAKE_CXX_FLAGS}")
list(FILTER game_flags INCLUDE REGEX "^-(m|ffp-)")
target_compile_options(saintseiya PRIVATE ${game_flags})
message(STATUS "saintseiya: opciones del juego ${game_flags}")
target_compile_definitions(saintseiya PRIVATE PS2_GPU)
target_include_directories(saintseiya SYSTEM PRIVATE "${SS_RUNTIME}/runtime/include" "${SS_RUNTIME}/host")
target_link_libraries(saintseiya PRIVATE ss_assets ss_mods ss_interp ss_net ss_platform ${game_library} ${runtime_library})
if(WIN32)
    add_dependencies(saintseiya ss_sdl3_dll)  # tambien con --target saintseiya: sin esa DLL al lado no abre
    target_link_options(saintseiya PRIVATE -Wl,--stack,16777216)
    target_link_libraries(saintseiya PRIVATE winmm "${SS_RUNTIME}/third_party/wgpu-native/lib/libwgpu_native.a" ws2_32 userenv ntdll synchronization pthread
        kernel32 user32 gdi32 shell32 ole32 oleaut32 uuid comdlg32 advapi32)
    foreach(dll dxcompiler.dll dxil.dll)
        if(EXISTS "${SS_RUNTIME}/third_party/dxc/${dll}")
            add_custom_command(TARGET saintseiya POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different "${SS_RUNTIME}/third_party/dxc/${dll}" $<TARGET_FILE_DIR:saintseiya>)
        endif()
    endforeach()
else()
    target_link_libraries(saintseiya PRIVATE "${SS_RUNTIME}/third_party/wgpu-native/lib/libwgpu_native.a" pthread dl m)
endif()

# Golden masters de VU1 (tools/vu1_parallel_bench.py los captura en tests/vu1_golden, que no se versiona: llevan datos del juego).
# Se corren con los programas compilados del juego y con el intérprete; sin capturas, la prueba se omite.
add_executable(vu1_recomp_test tests/native/vu1_recomp_test.cpp)
set_target_properties(vu1_recomp_test PROPERTIES CXX_EXTENSIONS ON)
target_compile_options(vu1_recomp_test PRIVATE ${game_flags})
target_compile_definitions(vu1_recomp_test PRIVATE PS2_GPU)
target_include_directories(vu1_recomp_test SYSTEM PRIVATE "${SS_RUNTIME}/runtime/include")
get_target_property(game_links saintseiya LINK_LIBRARIES)
list(FILTER game_links EXCLUDE REGEX "^ss_")
target_link_libraries(vu1_recomp_test PRIVATE ${game_links})
if(WIN32)
    target_link_options(vu1_recomp_test PRIVATE -Wl,--stack,16777216)
endif()
foreach(backend vu1_recomp_test vu1_recomp_test_interp)
    add_test(NAME ${backend} COMMAND vu1_recomp_test "${CMAKE_SOURCE_DIR}/tests/vu1_golden")
    set_tests_properties(${backend} PROPERTIES SKIP_RETURN_CODE 77)
endforeach()
set_tests_properties(vu1_recomp_test_interp PROPERTIES ENVIRONMENT PS2_VU_INTERPRET=1)
