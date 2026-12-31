# CROSSRETRO: the play history and its medals.
add_executable(PlayStatsTest
  PlayStatsTest.cpp
  ${REPO_ROOT}/src/games/PlayHistory.cpp
  ${REPO_ROOT}/src/games/PlayStats.cpp
  ${REPO_ROOT}/src/stats/ReadingStats.cpp
)
target_include_directories(PlayStatsTest PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/stubs
  ${REPO_ROOT}/test/reading_stats/stubs
  ${REPO_ROOT}/src
)
target_link_libraries(PlayStatsTest PRIVATE crosspoint_test_common GTest::gtest_main)
gtest_discover_tests(PlayStatsTest)
