# Sources
file(GLOB SRCS_G "*.cpp")
MACRO_SOURCES_AUTO(SRCS ${SRCS_G})

# Headers
file(GLOB HDRS_G "*.h")
MACRO_HEADERS_AUTO(SRCS ${HDRS_G})

# E1 dependency rule (see E1/cmake/E1DependencyCheck.cmake)
E1_CHECK_DEPENDENCIES(E1Network "${SRCS_G};${HDRS_G}")

add_library(E1Network ${SRCS})
if(MSVC)
	target_precompile_headers(E1Network
	PRIVATE
	$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/E1Network.h>
	)
endif()

if(MSVC)
	set_target_properties (E1Network PROPERTIES FOLDER "E1" )
endif()

set_target_properties(E1Network
	PROPERTIES
	OUTPUT_NAME E1Network
)

target_include_directories(E1Network
	PUBLIC
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>
	PRIVATE
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../B1>
)

if(WIN32)
	target_compile_definitions(E1Network PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
