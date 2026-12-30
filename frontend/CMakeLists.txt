cmake_minimum_required(VERSION 3.24)
project(WWECollectionUI LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(SDL3_SOURCE "" CACHE PATH "Local SDL3 source tree")
if(NOT EXISTS "${SDL3_SOURCE}/CMakeLists.txt")
    message(FATAL_ERROR "Set SDL3_SOURCE to the local SDL3 source tree")
endif()
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_RENDER ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory("${SDL3_SOURCE}" "${CMAKE_CURRENT_BINARY_DIR}/sdl3" EXCLUDE_FROM_ALL)
# Caminhos relativos a raiz do repositorio; ajuste via -D se os fontes estiverem em outro lugar.
set(COLLECTION_MEDIA_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/../media" CACHE PATH "collection_media source (media/ na raiz)")
# Os arquivos do COGBox (MIT, commit 43b3a4bb) que o frontend compila ficam no proprio repositorio.
set(COGBOX_UPSTREAM_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/third_party/cogbox-upstream" CACHE PATH "Arquivos do COGBox usados pelo frontend")
add_subdirectory("${COLLECTION_MEDIA_SOURCE}" "${CMAKE_CURRENT_BINARY_DIR}/collection-media")
file(GLOB launcher_sources CONFIGURE_DEPENDS src/*.cpp)
# collection_media uses the same COGBox reader with the 2011 disc fingerprint extension.
list(FILTER launcher_sources EXCLUDE REGEX "/x360fs[.]cpp$")
# 0.1.5: o visual da colecao (theme_wwe.cpp) no lugar do theme.cpp do COGBox, que fica como referencia.
list(FILTER launcher_sources EXCLUDE REGEX "/theme[.]cpp$")
file(GLOB lzma_sources CONFIGURE_DEPENDS third_party/lzma/*.c)
set(imgui third_party/imgui)
add_executable(WWECollection WIN32 ${launcher_sources} ${lzma_sources}
    collection.rc
    ${imgui}/imgui.cpp ${imgui}/imgui_draw.cpp ${imgui}/imgui_tables.cpp ${imgui}/imgui_widgets.cpp
    ${imgui}/imgui_impl_sdl3.cpp ${imgui}/imgui_impl_sdlrenderer3.cpp third_party/miniz/miniz.c
    "${COGBOX_UPSTREAM_ROOT}/Gears2-Native/src/layer2_ue3/prebuild_lzx.cpp" "${COGBOX_UPSTREAM_ROOT}/Gears2-Native/src/layer0_xenos/ui/achievements_data.cpp"
    "${COGBOX_UPSTREAM_ROOT}/Gears2-Native/src/layer0_xenos/ui/achievements_browser_model.cpp" "${COGBOX_UPSTREAM_ROOT}/Gears2-Native/src/layer0_xenos/ui/achievements_popup_logic.cpp"
    "${COGBOX_UPSTREAM_ROOT}/Gears3-Native/src/layer2_ue3/modcore/modcore.cpp")
target_include_directories(WWECollection PRIVATE src third_party third_party/ffmpeg-9.0.2/include ${imgui}
    "${COGBOX_UPSTREAM_ROOT}/Gears2-Native/src/layer2_ue3/include" "${COGBOX_UPSTREAM_ROOT}/Gears2-Native/src/layer0_xenos/include" "${COGBOX_UPSTREAM_ROOT}/Gears3-Native/src/layer2_ue3")
target_compile_definitions(WWECollection PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX Z7_EXTRACT_ONLY)
if(MSVC)
    target_compile_options(WWECollection PRIVATE /utf-8 /bigobj /MP4)
endif()
target_link_libraries(WWECollection PRIVATE SDL3::SDL3-static collection_media
    shell32 ole32 oleaut32 uuid winhttp bcrypt advapi32 dxgi comdlg32 version wintrust crypt32
    user32 gdi32 winmm imm32 setupapi cfgmgr32 hid dinput8)


# Keep the original front end and the existing collection command handler side by side.
set(COLLECTION_R6_EXE "" CACHE FILEPATH "Existing r6 Collection.exe")
if(COLLECTION_R6_EXE)
    if(NOT EXISTS "${COLLECTION_R6_EXE}")
        message(FATAL_ERROR "COLLECTION_R6_EXE does not exist")
    endif()
    add_custom_target(WWECollectionRuntime ALL
        DEPENDS WWECollection
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/../../../../packaging/Update-Ports.ps1" "$<TARGET_FILE_DIR:WWECollection>/Update-Ports.ps1"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/../../../../packaging/Install-PortRelease.ps1" "$<TARGET_FILE_DIR:WWECollection>/Install-PortRelease.ps1"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${COLLECTION_R6_EXE}" "$<TARGET_FILE_DIR:WWECollection>/Collection.exe"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/../../LICENSE"
            "${CMAKE_CURRENT_SOURCE_DIR}/../../LEGAL.md"
            "${CMAKE_CURRENT_SOURCE_DIR}/../../THIRD_PARTY_NOTICES.md"
            "${CMAKE_CURRENT_SOURCE_DIR}/../../../../packaging/CREDITS.md"
            "$<TARGET_FILE_DIR:WWECollection>"
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/lang" "$<TARGET_FILE_DIR:WWECollection>/lang"
        VERBATIM)
endif()

