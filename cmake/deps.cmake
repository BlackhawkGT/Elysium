# Third-party libraries, fetched into build/_deps at pinned versions (nothing is installed system-wide).
include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

FetchContent_Declare(VulkanHeaders
    GIT_REPOSITORY https://github.com/KhronosGroup/Vulkan-Headers.git
    GIT_TAG v1.4.372
    GIT_SHALLOW TRUE)
FetchContent_Declare(volk
    GIT_REPOSITORY https://github.com/zeux/volk.git
    GIT_TAG 1.4.350
    GIT_SHALLOW TRUE)
FetchContent_Declare(vk_bootstrap
    GIT_REPOSITORY https://github.com/charles-lunarg/vk-bootstrap.git
    GIT_TAG v1.4.372
    GIT_SHALLOW TRUE)
FetchContent_Declare(VulkanMemoryAllocator
    GIT_REPOSITORY https://github.com/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator.git
    GIT_TAG v3.5.0
    GIT_SHALLOW TRUE)
FetchContent_Declare(SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.4.22
    GIT_SHALLOW TRUE)
# glslang 16.7.0 (BSD, MIT and Apache 2.0) compiles the shaders from GLSL to SPIR-V when the game starts
FetchContent_Declare(glslang
    GIT_REPOSITORY https://github.com/KhronosGroup/glslang.git
    GIT_TAG 16.7.0
    GIT_SHALLOW TRUE)
# stb_truetype 1.28 (public domain or MIT) turns a font file into letter images for the menus.
FetchContent_Declare(stb_truetype
    URL https://raw.githubusercontent.com/nothings/stb/9f755b604db3492df2cbeb39bf84b81e3e3932e3/stb_truetype.h
    URL_HASH SHA256=428cfe93520f2aed5e413a220b0db5bba5b17e2ebe5a64e4a8efa9eeeb67ec5f
    DOWNLOAD_NO_EXTRACT TRUE
    DOWNLOAD_DIR ${FETCHCONTENT_BASE_DIR}/stb_truetype-src)
# The Inter font 4.1 (SIL Open Font License 1.1) for the menus; the program uses extras/ttf/Inter-SemiBold.ttf
FetchContent_Declare(inter_font
    URL https://github.com/rsms/inter/releases/download/v4.1/Inter-4.1.zip
    URL_HASH SHA256=9883fdd4a49d4fb66bd8177ba6625ef9a64aa45899767dde3d36aa425756b11e)
# BIZ UDPGothic 1.051 by Morisawa (SIL Open Font License 1.1) for the game's text in sharp letters, English and
# Japanese; the program uses BIZUDPGothic-Regular.ttf and -Bold.ttf.
FetchContent_Declare(biz_ud_gothic
    URL https://github.com/googlefonts/morisawa-biz-ud-gothic/releases/download/v1.051/BIZUDGothic.zip
    URL_HASH SHA256=30692df621b92df13b88f1360aed1ab6ae50de441bce751a396c6439045cd759)

# SDL: static library only, no tests or examples
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
# volk: take the Vulkan headers from Vulkan-Headers above, not from an installed SDK
set(VOLK_PULL_IN_VULKAN OFF CACHE BOOL "" FORCE)
set(VK_BOOTSTRAP_TEST OFF CACHE BOOL "" FORCE)
set(VMA_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)
set(VMA_BUILD_DOCUMENTATION OFF CACHE BOOL "" FORCE)
# Only glslang's library, for GLSL, without SPIRV-Tools' optimizer
set(ENABLE_GLSLANG_BINARIES OFF CACHE BOOL "" FORCE)
set(ENABLE_HLSL OFF CACHE BOOL "" FORCE)
set(ENABLE_OPT OFF CACHE BOOL "" FORCE)
set(ENABLE_SPVREMAPPER OFF CACHE BOOL "" FORCE)
set(GLSLANG_TESTS OFF CACHE BOOL "" FORCE)
set(GLSLANG_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
set(BUILD_EXTERNAL OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(VulkanHeaders volk vk_bootstrap VulkanMemoryAllocator SDL3 glslang stb_truetype inter_font
    biz_ud_gothic)
target_link_libraries(volk PUBLIC Vulkan::Headers)

# MoltenVK 1.4.2 (Apache 2.0), Vulkan on macOS
if (APPLE AND NOT IOS)
    FetchContent_Declare(moltenvk
        URL https://github.com/KhronosGroup/MoltenVK/releases/download/v1.4.2/MoltenVK-macos.tar
        URL_HASH SHA256=f95765a6229cb7b915990a2890ce12ebe36a730b021545d3d52ae69ce4c4024e)
    FetchContent_MakeAvailable(moltenvk)
    set(ELYSIUM_MOLTENVK "${moltenvk_SOURCE_DIR}/MoltenVK/dynamic/dylib/macOS/libMoltenVK.dylib")
endif()
