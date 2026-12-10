include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/E1DependencyCheck.cmake)

# E1 modules in dependency order. E1_DECLARE_MODULE(<module> <dependencies...>)
# a dependency must be declared above, so E1 modules can not depend on each other mutually.
E1_DECLARE_MODULE(E1Base)
E1_DECLARE_MODULE(E1Network E1Base)
E1_DECLARE_MODULE(E1Message E1Base)
E1_DECLARE_MODULE(E1Service E1Base E1Network E1Message)
E1_DECLARE_MODULE(E1ServiceArbitration E1Base E1Network E1Message E1Service)
E1_DECLARE_MODULE(E1ServiceGateway E1Base E1Network E1Message E1Service)

add_subdirectory(E1Base)
add_subdirectory(E1Network)
add_subdirectory(E1Message)
add_subdirectory(E1Service)
add_subdirectory(E1ServiceArbitration)
add_subdirectory(E1ServiceGateway)
