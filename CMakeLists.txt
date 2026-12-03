cmake_minimum_required(VERSION 3.25)
project(VelyraUtils DESCRIPTION "C++ utilities for Velyra projects")

include(VelyraBuildUtils/VelyraBuildUtils.cmake)

vl_fetch_spdlog()

vl_fetch_nlohmann_json()

set(VELYRA_UTILS_HEADERS
    include/VelyraUtils/VelyraUtils.hpp
    include/VelyraUtils/VelyraEnum.hpp
    include/VelyraUtils/ExportUtils.hpp
    include/VelyraUtils/TypeTraits.hpp
    include/VelyraUtils/Concepts.hpp
    include/VelyraUtils/PlatformDetection.hpp
    include/VelyraUtils/Math.hpp
    include/VelyraUtils/CpuFeatures.hpp
    include/VelyraUtils/Random.hpp
    include/VelyraUtils/Hash.hpp

    include/VelyraUtils/DevUtils/MacroExpansion.hpp
    include/VelyraUtils/DevUtils/PrivateMemberGetter.hpp
    include/VelyraUtils/DevUtils/Conditions.hpp
    include/VelyraUtils/DevUtils/JsonSerializer.hpp
    include/VelyraUtils/DevUtils/Fmt.hpp
    include/VelyraUtils/DevUtils/CartesianProduct.hpp
    include/VelyraUtils/DevUtils/PrettyTypeFormatter.hpp

    include/VelyraUtils/Types/Types.hpp
    include/VelyraUtils/Types/SymbolicTypes.hpp
    include/VelyraUtils/Types/Color.hpp
    include/VelyraUtils/Types/KeyVector.hpp

    include/VelyraUtils/Clock/Clock.hpp

    include/VelyraUtils/Threading/Worker.hpp
    include/VelyraUtils/Threading/ThreadPool.hpp

    include/VelyraUtils/Memory/View.hpp

    include/VelyraUtils/Conversions/Json.hpp
    include/VelyraUtils/Conversions/String.hpp

    include/VelyraUtils/IO/FileSystemUtils.hpp
    include/VelyraUtils/IO/IncludeFileSystem.hpp

    include/VelyraUtils/Logging/Logging.hpp
    include/VelyraUtils/Logging/LoggingFwd.hpp
    include/VelyraUtils/Logging/Formatters.hpp
)

set(VELYRA_UTILS_SRC
    src/CpuFeatures.cpp
    src/Random.cpp

    src/Types/SymbolicTypes.cpp

    src/DevUtils/PrettyTypeFormatter.cpp

    src/Threading/Worker.cpp
    src/Threading/ThreadPool.cpp

    src/IO/FileSystemUtils.cpp

    src/Logging/Logging.cpp
)

add_library(VelyraUtils STATIC ${VELYRA_UTILS_HEADERS} ${VELYRA_UTILS_SRC})
vl_configure_target(VelyraUtils)
target_include_directories(VelyraUtils PUBLIC include)
target_link_libraries(VelyraUtils PUBLIC spdlog::spdlog nlohmann_json::nlohmann_json)

set(VELYRA_UTILS_TEST_SRC
    test/Utils.hpp

    test/TestvelyraUtils.cpp
    test/TestVelyraEnum.cpp
    test/TestConcepts.cpp
    test/TestTypeTraits.cpp
    test/TestMath.cpp
    test/TestHash.cpp

    test/Clock/TestClock.cpp

    test/Types/TestSymbolicTypes.cpp
    test/Types/TestKeyVector.cpp

    # test/DevUtils/TestConditions.cpp
    test/DevUtils/TestJsonSerializer.cpp
    test/DevUtils/TestCartesianProduct.cpp

    # test/Threading/TestThreading.cpp

    test/Memory/TestView.cpp

    test/Conversions/TestToJson.cpp
    test/Conversions/TestFromJson.cpp
    test/Conversions/TestFromString.cpp
    test/Conversions/TestToString.cpp
    test/Conversions/TestJsonSerializable.cpp

    test/Logging/TestLogging.cpp
)

if (BUILD_TESTING)
    add_executable(TestVelyraUtils ${VELYRA_UTILS_TEST_SRC})
    target_include_directories(TestVelyraUtils PUBLIC include)
    target_link_libraries(TestVelyraUtils PUBLIC VelyraUtils)
    vl_configure_test_target(TestVelyraUtils)

    add_coverage_target(
        TARGET_NAME TestVelyraUtils
        COVERAGE_NAME coverage
        EXECUTABLE TestVelyraUtils
    )
endif ()
