cmake_minimum_required(VERSION 3.16)
project(Esbozo VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
    enable_language(RC)
endif()

if(NOT CMAKE_PREFIX_PATH)
    set(CMAKE_PREFIX_PATH "E:/E/Qt/6.12.0/msvc2022_64")
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets OPTIONAL_COMPONENTS Multimedia)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(SOURCES
    src/main.cpp
    resources/resources.qrc
    src/ui/BlockWidgets.cpp
    src/ui/Dialogs.cpp
    src/ui/EsbozoWindow.cpp
    src/ui/NativeDialogs.cpp
    src/ui/Wizard.cpp
    src/io/MarkdownExporter.cpp
    src/io/ProjectFile.cpp
)

set(HEADERS
    src/core/Block.hpp
    src/core/TitleBlock.hpp
    src/core/SubtitleBlock.hpp
    src/core/ParagraphBlock.hpp
    src/core/ImageBlock.hpp
    src/core/GraphBlock.hpp
    src/core/EquationBlock.hpp
    src/core/TableBlock.hpp
    src/core/GraphRenderer.hpp
    src/core/EquationRenderer.hpp
    src/core/TableRenderer.hpp
    src/core/Document.hpp
    src/core/InlineMarkup.hpp
    src/core/CommandProcessor.hpp
    src/core/PdfExporter.hpp
    src/ui/Backdrop.hpp
    src/ui/Theme.hpp
    src/ui/Sounds.hpp
    src/ui/BlockWidgets.hpp
    src/ui/Dialogs.hpp
    src/ui/EsbozoWindow.hpp
    src/ui/NativeDialogs.hpp
    src/ui/Wizard.hpp
    src/io/GraphCsv.hpp
    src/io/MarkdownExporter.hpp
    src/io/ProjectFile.hpp
)

if(WIN32)
    configure_file(resources/Esbozo.rc.in ${CMAKE_CURRENT_BINARY_DIR}/Esbozo.rc @ONLY)
    list(APPEND SOURCES ${CMAKE_CURRENT_BINARY_DIR}/Esbozo.rc)
endif()

add_executable(Esbozo
    ${SOURCES}
    ${HEADERS}
)

set_target_properties(Esbozo PROPERTIES WIN32_EXECUTABLE ON)

target_include_directories(Esbozo PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(Esbozo PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)

if(WIN32 AND TARGET Qt6::EntryPoint)
    target_link_libraries(Esbozo PRIVATE Qt6::EntryPoint)
endif()

if(TARGET Qt6::Multimedia)
    target_link_libraries(Esbozo PRIVATE Qt6::Multimedia)
    target_compile_definitions(Esbozo PRIVATE ESBOZO_HAS_MULTIMEDIA)
endif()

install(TARGETS Esbozo RUNTIME DESTINATION .)

foreach(extra README.md CHANGELOG.md THIRD_PARTY_NOTICES.txt LICENSE.txt)
    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${extra})
        install(FILES ${extra} DESTINATION .)
    endif()
endforeach()

if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/docs)
    install(DIRECTORY docs/ DESTINATION docs)
endif()

install(FILES
    resources/fonts/OFL-TitilliumWeb.txt
    resources/fonts/OFL-ChakraPetch.txt
    resources/fonts/OFL-Vollkorn.txt
    DESTINATION licenses
)

if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/licenses)
    install(DIRECTORY licenses/ DESTINATION licenses)
endif()

if(WIN32)
    qt_generate_deploy_app_script(
        TARGET Esbozo
        OUTPUT_SCRIPT ESBOZO_DEPLOY_SCRIPT
        NO_UNSUPPORTED_PLATFORM_ERROR
        NO_TRANSLATIONS
    )
    install(SCRIPT ${ESBOZO_DEPLOY_SCRIPT})
endif()
