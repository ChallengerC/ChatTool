####
set(AppName   "ChatToolClient")
set(AppFolder "apps")

#
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

####
# Qt5
find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets)

#
set(INCLUDE_DIRS
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_BINARY_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/GUI
)

#
set(LINK_DIRS
)

#
set(DEPEND_LIBS
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
)

#
set(COMPILE_DEFS
)

#
file(GLOB_RECURSE app_hdrs "*.h" "*.hpp")
file(GLOB_RECURSE app_srcs "*.c" "*.cpp" "*.proto")
file(GLOB_RECURSE app_qrcs "*.qrc")

####
#
add_executable(${AppName}
               ${app_hdrs}
               ${app_srcs}
               ${app_qrcs})

#
target_link_libraries(${AppName}      PRIVATE ${DEPEND_LIBS})
target_include_directories(${AppName} PRIVATE ${INCLUDE_DIRS})
target_link_directories(${AppName}    PRIVATE ${LINK_DIRS})
target_compile_definitions(${AppName} PRIVATE ${COMPILE_DEFS})
#
set_target_properties(${AppName}
                      PROPERTIES
                      FOLDER        ${AppFolder}
                      PROJECT_LABEL "[APPS]${AppName}")