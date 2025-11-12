# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "src\\CMakeFiles\\DroneTelemetrySim_autogen.dir\\AutogenUsed.txt"
  "src\\CMakeFiles\\DroneTelemetrySim_autogen.dir\\ParseCache.txt"
  "src\\DroneTelemetrySim_autogen"
  "tests\\CMakeFiles\\sim_tests_autogen.dir\\AutogenUsed.txt"
  "tests\\CMakeFiles\\sim_tests_autogen.dir\\ParseCache.txt"
  "tests\\sim_tests_autogen"
  )
endif()
