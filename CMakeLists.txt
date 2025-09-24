add_library(ICM20948 INTERFACE)
target_sources(ICM20948 INTERFACE ICM20948.cc)
target_include_directories(ICM20948 INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(ICM20948 INTERFACE pico_stdlib hardware_i2c hardware_spi)
