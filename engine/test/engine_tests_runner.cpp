#include "object_test.h"
#include "node_test.h"
#include "camera_test.h"
#include "light_test.h"
#include "material_test.h"
#include "engine_test.h"
#include <iostream>

/**
 * @brief Main function to run all test suites.
 *
 * This function executes all test cases for the Object, Node, Camera,
 * and Light systems, and reports the results.
 *
 * @return Exit code: 0 if all tests pass, non-zero otherwise.
 */
int main() {
   std::cout << "Starting test runner...\n" << std::flush;

   bool all_tests_passed = true;

   std::cout << "\n=== Starting Engine Tests ===\n\n" << std::flush;

   std::cout << "Running Object System Tests...\n" << std::flush;
   std::cout << "-----------------------------\n" << std::flush;
   all_tests_passed &= test::run_object_tests();

   std::cout << "\nRunning Node System Tests...\n" << std::flush;
   std::cout << "-----------------------------\n" << std::flush;
   all_tests_passed &= test::run_node_tests();

   std::cout << "\nRunning Camera System Tests...\n" << std::flush;
   std::cout << "-----------------------------\n" << std::flush;
   all_tests_passed &= test::run_camera_tests();

   std::cout << "\nRunning Light System Tests...\n" << std::flush;
   std::cout << "-----------------------------\n" << std::flush;
   all_tests_passed &= test::run_light_tests();

   std::cout << "\nRunning Material System Tests...\n" << std::flush;
   std::cout << "-----------------------------\n" << std::flush;
   all_tests_passed &= test::run_material_tests();

   if (all_tests_passed) {
       std::cout << "\nAll tests passed successfully!\n";
   } else {
       std::cout << "\nSome tests failed. Check the logs above for details.\n";
   }

   return all_tests_passed ? 0 : 1;
}
