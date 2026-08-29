cmake_minimum_required(VERSION 3.22)

# Policy settings
set(CMAKE_POLICY_VERSION_MINIMUM 3.5 CACHE STRING "Minimum policy version" FORCE)

project(mrt0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# MSVC UTF-8
if(MSVC)
  add_compile_options("/utf-8")
endif()

# Source files
set(HEADERS
  glsl.h
)

set(COMMON_SOURCES
  glsl.cpp
)

set(SHADER_FILES
  pass1.vert
  pass1.frag
  pass2.vert
  pass2.frag
)

source_group("Header Files" FILES ${HEADERS})
source_group("Shader Files" FILES ${SHADER_FILES})

set(FETCHCONTENT_BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/libs")

if(APPLE)
  set(ICON_FILE "opengl.icns")

  # Target 1: mrt0 (MRT version)
  add_executable(${PROJECT_NAME} MACOSX_BUNDLE main1.cpp ${COMMON_SOURCES} ${HEADERS} ${SHADER_FILES} ${ICON_FILE})

  # Target 2: mrt0_single (Single Render Target version)
  add_executable(${PROJECT_NAME}_single MACOSX_BUNDLE main.cpp ${COMMON_SOURCES} ${HEADERS} ${SHADER_FILES} ${ICON_FILE})

  find_library(GLUT_LIBRARY GLUT)
  find_library(OPENGL_LIBRARY OpenGL)

  foreach(TARGET ${PROJECT_NAME} ${PROJECT_NAME}_single)
    target_link_libraries(${TARGET} PRIVATE ${GLUT_LIBRARY} ${OPENGL_LIBRARY})
    set_target_properties(${TARGET} PROPERTIES
      MACOSX_BUNDLE TRUE
      MACOSX_BUNDLE_GUI_IDENTIFIER "com.yourcompany.${TARGET}"
      MACOSX_BUNDLE_BUNDLE_NAME "${TARGET}"
      MACOSX_BUNDLE_BUNDLE_VERSION "1.0"
      MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
      MACOSX_BUNDLE_ICON_FILE "${ICON_FILE}"
      MACOSX_BUNDLE_COPYRIGHT "Copyright (c) 2026 Kohe Tokoi. All rights reserved."
      XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "com.yourcompany.${TARGET}"
      XCODE_GENERATE_SCHEME ON
    )
    set_source_files_properties(${SHADER_FILES} PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
    set_source_files_properties(${ICON_FILE} PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
  endforeach()

  set_property(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" PROPERTY XCODE_GENERATE_SCHEME ON)

elseif(WIN32)
  # Target 1: mrt0 (MRT version)
  add_executable(${PROJECT_NAME} main1.cpp ${COMMON_SOURCES} ${HEADERS} ${SHADER_FILES})

  # Target 2: mrt0_single (Single Render Target version)
  add_executable(${PROJECT_NAME}_single main.cpp ${COMMON_SOURCES} ${HEADERS} ${SHADER_FILES})

  include(FetchContent)
  FetchContent_Declare(
    glew
    GIT_REPOSITORY https://github.com/Perlmint/glew-cmake.git
    GIT_TAG glew-cmake-2.3.1
  )
  set(ONLY_LIBS ON CACHE BOOL "" FORCE)
  set(BUILD_UTILS OFF CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(glew)
  if(TARGET libglew_static)
    set_target_properties(libglew_static PROPERTIES INTERFACE_COMPILE_DEFINITIONS "GLEW_STATIC")
  endif()

  FetchContent_Declare(
    freeglut
    GIT_REPOSITORY https://github.com/FreeGLUTProject/freeglut.git
    GIT_TAG master
  )
  set(FREEGLUT_BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
  set(FREEGLUT_BUILD_DEMOS OFF CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(freeglut)

  find_package(OpenGL REQUIRED)

  foreach(TARGET ${PROJECT_NAME} ${PROJECT_NAME}_single)
    target_include_directories(${TARGET} PRIVATE
      "${freeglut_SOURCE_DIR}/include"
      "${glew_SOURCE_DIR}/include"
    )
    target_link_libraries(${TARGET} PRIVATE libglew_static freeglut_static OpenGL::GL OpenGL::GLU)
    target_compile_definitions(${TARGET} PRIVATE FREEGLUT_STATIC GLEW_STATIC)

    foreach(RESOURCE_FILE IN LISTS SHADER_FILES)
      add_custom_command(TARGET ${TARGET} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${TARGET}>"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
          "${CMAKE_CURRENT_SOURCE_DIR}/${RESOURCE_FILE}"
          "$<TARGET_FILE_DIR:${TARGET}>"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
          "${CMAKE_CURRENT_SOURCE_DIR}/${RESOURCE_FILE}"
          "${CMAKE_CURRENT_BINARY_DIR}"
      )
    endforeach()
    set_target_properties(${TARGET} PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:${TARGET}>")
  endforeach()

  set_property(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})

else()
  # Linux
  add_executable(${PROJECT_NAME} main1.cpp ${COMMON_SOURCES} ${HEADERS} ${SHADER_FILES})
  add_executable(${PROJECT_NAME}_single main.cpp ${COMMON_SOURCES} ${HEADERS} ${SHADER_FILES})

  include(FetchContent)
  FetchContent_Declare(
    glew
    GIT_REPOSITORY https://github.com/Perlmint/glew-cmake.git
    GIT_TAG glew-cmake-2.3.1
  )
  set(ONLY_LIBS ON CACHE BOOL "" FORCE)
  set(BUILD_UTILS OFF CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(glew)
  if(TARGET libglew_static)
    set_target_properties(libglew_static PROPERTIES INTERFACE_COMPILE_DEFINITIONS "GLEW_STATIC")
  endif()

  set(OpenGL_GL_PREFERENCE "LEGACY")
  find_package(OpenGL REQUIRED)
  find_package(GLUT REQUIRED)

  foreach(TARGET ${PROJECT_NAME} ${PROJECT_NAME}_single)
    target_include_directories(${TARGET} PRIVATE
      ${glew_SOURCE_DIR}/include
    )
    target_compile_definitions(${TARGET} PRIVATE GLEW_STATIC)
    target_link_libraries(${TARGET}
      PRIVATE
      libglew_static
      ${OPENGL_LIBRARIES}
      GLUT::GLUT
      m
    )

    foreach(RESOURCE_FILE IN LISTS SHADER_FILES)
      add_custom_command(TARGET ${TARGET} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${TARGET}>"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
          "${CMAKE_CURRENT_SOURCE_DIR}/${RESOURCE_FILE}"
          "$<TARGET_FILE_DIR:${TARGET}>"
      )
    endforeach()
  endforeach()

endif()
