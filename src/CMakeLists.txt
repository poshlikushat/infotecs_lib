set(LIB_SOURCES
        Logger.cpp
)

add_library(SimpleLogger SHARED ${LIB_SOURCES})

target_compile_definitions(SimpleLogger PRIVATE LOGGER_EXPORTS)

target_include_directories(SimpleLogger PUBLIC ${CMAKE_SOURCE_DIR}/include)