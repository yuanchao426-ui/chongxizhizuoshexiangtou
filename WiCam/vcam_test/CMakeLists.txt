cmake_minimum_required(VERSION 3.20)
project(vcam_test CXX)
set(CMAKE_CXX_STANDARD 17)
set(SOFTCAM_DIR "C:/dev/softcam" CACHE PATH "Softcam 目录")

add_executable(vcam_test main.cpp)
target_compile_options(vcam_test PRIVATE /utf-8)
target_include_directories(vcam_test PRIVATE "${SOFTCAM_DIR}/dist/include")
target_link_libraries(vcam_test PRIVATE "${SOFTCAM_DIR}/dist/lib/x64/softcam.lib")
add_custom_command(TARGET vcam_test POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
  "${SOFTCAM_DIR}/dist/bin/x64/softcam.dll" $<TARGET_FILE_DIR:vcam_test>)