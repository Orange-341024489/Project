cmake_minimum_required(VERSION 3.12.4)

project(LVGL_Demo C CXX)

# ????C???
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# ????????
add_subdirectory(lvgl)
add_subdirectory(lv_drivers)
add_subdirectory(lv_demos)
add_subdirectory(lv_100ask_teach_demos)

# ????????????
add_executable(${PROJECT_NAME} main.c)

# ?????
target_link_libraries(${PROJECT_NAME} lvgl lvgl::examples lvgl::demos lv_drivers)

# ????????
target_include_directories(${PROJECT_NAME} PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/lvgl
    ${CMAKE_CURRENT_SOURCE_DIR}/lv_drivers
    ${CMAKE_CURRENT_SOURCE_DIR}/lv_demos/src
    ${CMAKE_CURRENT_SOURCE_DIR}/lv_100ask_teach_demos/src
)

# ??????????
target_compile_definitions(${PROJECT_NAME} PRIVATE
    LV_CONF_INCLUDE_SIMPLE=1
    LV_USE_100ASK_DEMO_COURSE_2_1_1=1
)

# ???????????
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(${PROJECT_NAME} PRIVATE -Og -g)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -O2)
endif()
