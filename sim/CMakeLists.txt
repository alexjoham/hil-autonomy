add_library(hil_sim_io STATIC src/tumftm_track.cpp)
add_library(hil::sim_io ALIAS hil_sim_io)
target_include_directories(hil_sim_io PUBLIC include)
target_link_libraries(hil_sim_io PUBLIC hil::core PRIVATE hil_warnings)

add_executable(hil_sim src/main.cpp)
target_link_libraries(hil_sim PRIVATE hil::sim_io hil_warnings)

add_subdirectory(tests)
