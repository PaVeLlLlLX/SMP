
add_executable(unit_tests 
    main_test.cpp 
    test_vector.cpp
    test_list.cpp
    test_map.cpp
)

target_link_libraries(unit_tests persistent_core)