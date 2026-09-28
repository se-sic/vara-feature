add_vara_unittest(
    VaRABDDSampleUnitTests
    VaRABDDSampleTest
    CoverageCheckTest.cpp
    EnumerateConfigsTest.cpp
    EnumerateInteractionsTest.cpp
    TWiseSamplerTest.cpp
    BDDSamplerTest.cpp
    ParseFMTest.cpp
    ${CMAKE_SOURCE_DIR}/Random_Sampler/src/InteractionCoverage.cpp
    ${CMAKE_SOURCE_DIR}/Random_Sampler/src/EnumerateConfigs.cpp
    ${CMAKE_SOURCE_DIR}/Random_Sampler/src/EnumerateInteractions.cpp
    ${CMAKE_SOURCE_DIR}/Random_Sampler/src/TWiseSampler.cpp
    ${CMAKE_SOURCE_DIR}/Random_Sampler/src/BDDSampler.cpp
    ${CMAKE_SOURCE_DIR}/Random_Sampler/src/ParseFM.cpp
    ${CMAKE_SOURCE_DIR}/BDD/src/Probabilities.cpp
  )

target_link_libraries(VaRABDDSampleTest PRIVATE bdd)

target_include_directories(VaRABDDSampleTest PRIVATE
  ${CMAKE_SOURCE_DIR}/BDD/include
  ${CMAKE_SOURCE_DIR}/Random_Sampler/include
)

target_compile_definitions(VaRABDDSampleTest PRIVATE
  BDD_TEST_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
)
