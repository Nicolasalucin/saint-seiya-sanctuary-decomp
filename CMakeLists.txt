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
if(ANDROID)
    add_compile_options(-fsigned-char -fvisibility=hidden)  # en ARM char no tiene signo; el motor y el juego se compilan igual
endif()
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
find_package(Threads REQUIRED)
target_link_libraries(ss_assets PUBLIC Threads::Threads)
add_executable(ss_assets_cli src/assets/cli.cpp)
target_link_libraries(ss_assets_cli PRIVATE ss_assets)

enable_testing()
add_executable(ss_assets_test tests/native/assets_test.cpp)
target_link_libraries(ss_assets_test PRIVATE ss_assets)
add_test(NAME assets COMMAND ss_assets_test ${CMAKE_CURRENT_BINARY_DIR}/assets_test)

# --- mods: la cascada mods/ -> assets/ y la plantilla para armar uno. Solo C++20 estandar ------------------------------------------
add_library(ss_mods STATIC src/mods/image.cpp src/mods/adx.cpp src/mods/cascade.cpp src/mods/characters.cpp src/mods/flac.cpp src/mods/swdm.cpp src/mods/manifest.cpp src/mods/presets.cpp)
target_link_libraries(ss_mods PUBLIC ss_assets Threads::Threads)
add_executable(ss_mods_cli src/mods/cli.cpp)
target_link_libraries(ss_mods_cli PRIVATE ss_mods)
add_executable(ss_mods_test tests/native/mods_test.cpp)
target_link_libraries(ss_mods_test PRIVATE ss_mods)
add_test(NAME mods COMMAND ss_mods_test ${CMAKE_CURRENT_BINARY_DIR}/mods_test)
add_executable(ss_manifest_test tests/native/manifest_test.cpp)
target_link_libraries(ss_manifest_test PRIVATE ss_mods)
add_test(NAME manifest COMMAND ss_manifest_test ${CMAKE_CURRENT_BINARY_DIR}/manifest_test)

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
if(ANDROID)  # tools/android/build_apk.py: la biblioteca de SDL viene en su .aar, sin SDL3Config.cmake
    set(SS_SDL3_AAR "" CACHE PATH "carpeta con el .aar de SDL3 descomprimido")
    add_library(SDL3::SDL3 SHARED IMPORTED)
    set_target_properties(SDL3::SDL3 PROPERTIES IMPORTED_LOCATION "${SS_SDL3_AAR}/prefab/modules/SDL3-shared/libs/android.arm64-v8a/libSDL3.so"
        INTERFACE_INCLUDE_DIRECTORIES "${SS_SDL3_AAR}/prefab/modules/SDL3-Headers/include")
    set(SDL3_FOUND TRUE)
elseif(NOT SDL3_DIR AND EXISTS "${CMAKE_SOURCE_DIR}/build/sdl3/lib/cmake/SDL3")
    set(SDL3_DIR "${CMAKE_SOURCE_DIR}/build/sdl3/lib/cmake/SDL3" CACHE PATH "carpeta de SDL3Config.cmake" FORCE)
endif()
if(NOT ANDROID)
    find_package(SDL3 3.2 CONFIG QUIET)
endif()
if(NOT SDL3_FOUND)
    message(STATUS "SDL3 no esta: se compilan solo assets e interp (Windows: python tools/setup/fetch_sdl3.py)")
    return()
endif()
add_library(ss_platform STATIC src/platform/platform.cpp src/platform/gpu_sdl.cpp src/platform/gpu_gl.cpp src/platform/gpu_gdi.cpp src/platform/main.cpp)
target_include_directories(ss_platform PUBLIC src)
target_link_libraries(ss_platform PUBLIC SDL3::SDL3)
if(ANDROID)
    target_sources(ss_platform PRIVATE src/platform/android.cpp src/platform/vk_cache.cpp)
    target_link_libraries(ss_platform PUBLIC android log)
endif()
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
set(game_sources src/app/main.cpp src/app/vu1_bench.cpp src/app/mods_host.cpp src/app/shader_check.cpp src/app/setup.cpp src/app/settings.cpp src/online/art.cpp src/online/play.cpp src/online/process.cpp)
if(ANDROID)  # la actividad de SDL carga libmain.so y llama a su main
    add_library(saintseiya SHARED ${game_sources} src/app/phone_mods.cpp)
    set_target_properties(saintseiya PROPERTIES OUTPUT_NAME main)
    target_link_options(saintseiya PRIVATE -Wl,-z,max-page-size=16384 -Wl,--gc-sections -Wl,-Bsymbolic -Wl,--build-id=sha1)
else()
    add_executable(saintseiya ${game_sources})
endif()
set_target_properties(saintseiya PROPERTIES WIN32_EXECUTABLE ON CXX_EXTENSIONS ON)
# Las mismas opciones con las que se compilo el juego (scripts/cxx.sh elige AVX2 segun la PC): sus encabezados tienen codigo en linea.
load_cache("${SS_RUNTIME}/build/native-saintseiya" READ_WITH_PREFIX game_ CMAKE_CXX_FLAGS)
separate_arguments(game_flags NATIVE_COMMAND "${game_CMAKE_CXX_FLAGS}")
list(FILTER game_flags INCLUDE REGEX "^-(m|ffp-)")
target_compile_options(saintseiya PRIVATE ${game_flags})
message(STATUS "saintseiya: opciones del juego ${game_flags}")
target_compile_definitions(saintseiya PRIVATE PS2_GPU)
# En una CPU que no alcanza, saintseiya (AVX2) abre saintseiya_sse41 y, si no puede, avisa (issue #1). Biblioteca aparte: no lleva las
# opciones del juego. El de SSE4.1 es este mismo proyecto con un SS_RUNTIME compilado con -msse4.1 (tools/run/build-sse41.sh).
if("-mavx2" IN_LIST game_flags)
    set(game_cpu avx2)
elseif("-msse4.1" IN_LIST game_flags)
    set(game_cpu sse4.1)
    set_target_properties(saintseiya PROPERTIES OUTPUT_NAME saintseiya_sse41)
endif()
if(game_cpu)
    add_library(ss_cpu_check OBJECT src/app/cpu_check.cpp)
    target_compile_definitions(ss_cpu_check PRIVATE SS_CPU="${game_cpu}")
    target_link_libraries(saintseiya PRIVATE ss_cpu_check)
    # Sin el otro ejecutable al lado (en build/ no esta), los dos tienen que avisar y salir.
    add_test(NAME cpu_check COMMAND saintseiya --headless --install-only)
    set_tests_properties(cpu_check PROPERTIES ENVIRONMENT "PS2_CPU_CHECK=none" PASS_REGULAR_EXPRESSION "este procesador .* no tiene")
endif()
target_include_directories(saintseiya SYSTEM PRIVATE "${SS_RUNTIME}/runtime/include" "${SS_RUNTIME}/host" "${SS_RUNTIME}/third_party/wgpu-native/include")
target_link_libraries(saintseiya PRIVATE ss_assets ss_mods ss_interp ss_net ss_platform ${game_library} ${runtime_library})
if(WIN32)
    add_dependencies(saintseiya ss_sdl3_dll)  # tambien con --target saintseiya: sin esa DLL al lado no abre
    target_link_options(saintseiya PRIVATE -Wl,--stack,16777216)
    target_link_libraries(saintseiya PRIVATE winmm "${SS_RUNTIME}/third_party/wgpu-native/lib/libwgpu_native.a" ws2_32 userenv ntdll synchronization pthread
        kernel32 user32 gdi32 opengl32 shell32 ole32 oleaut32 uuid comdlg32 advapi32)
    foreach(dll dxcompiler.dll dxil.dll)
        if(EXISTS "${SS_RUNTIME}/third_party/dxc/${dll}")
            add_custom_command(TARGET saintseiya POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different "${SS_RUNTIME}/third_party/dxc/${dll}" $<TARGET_FILE_DIR:saintseiya>)
        endif()
    endforeach()
elseif(ANDROID)
    target_link_libraries(saintseiya PRIVATE "${SS_RUNTIME}/third_party/wgpu-native/lib/libwgpu_native.a" android nativewindow log dl m "-Wl,--wrap=dlsym")  # src/platform/vk_cache.cpp
    return()  # las pruebas que siguen se corren en la PC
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
