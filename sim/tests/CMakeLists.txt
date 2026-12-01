add_executable(hil_sim_tests tumftm_track_test.cpp)
target_link_libraries(hil_sim_tests PRIVATE hil::sim_io hil_warnings GTest::gtest_main)
gtest_discover_tests(hil_sim_tests)
