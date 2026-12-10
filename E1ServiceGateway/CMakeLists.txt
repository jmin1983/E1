# Sources
file(GLOB SRCS_G "*.cpp")
MACRO_SOURCES_AUTO(SRCS ${SRCS_G})

# Headers
file(GLOB HDRS_G "*.h")
MACRO_HEADERS_AUTO(SRCS ${HDRS_G})

# E1 dependency rule (see E1/cmake/E1DependencyCheck.cmake)
E1_CHECK_DEPENDENCIES(E1ServiceGateway "${SRCS_G};${HDRS_G}")

add_library(E1ServiceGateway ${SRCS})
if(MSVC)
	target_precompile_headers(E1ServiceGateway
	PRIVATE
	$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/E1ServiceGateway.h>
	)
endif()

if(MSVC)
	set_target_properties (E1ServiceGateway PROPERTIES FOLDER "E1" )
endif()

set_target_properties(E1ServiceGateway
	PROPERTIES
	OUTPUT_NAME E1ServiceGateway
)

target_include_directories(E1ServiceGateway
	PUBLIC
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>
	PRIVATE
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../B1>
)

if(WIN32)
	target_compile_definitions(E1ServiceGateway PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
