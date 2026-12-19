find_package(Qt6 REQUIRED COMPONENTS Test)
find_package(GTest)

enable_testing(true)

add_custom_target(check COMMAND ${CMAKE_CTEST_COMMAND} --verbose --output-on-failure)

include_directories("../src")

set(TEST_FILES test-app.cpp test-db.cpp test-window.cpp test-idle-reader.cpp)
if(SANE_BREAK_CLI_CONTROL_ENABLED)
  list(APPEND TEST_FILES test-command.cpp)
endif()
set(UTIL_FILES dummy.h)

# app should use local settings
file(TOUCH ${CMAKE_CURRENT_BINARY_DIR}/SaneBreak.ini)

foreach(TEST_FILE ${TEST_FILES})
  get_filename_component(TEST_FILE_NAME "${TEST_FILE}" NAME_WLE)

  add_executable("${TEST_FILE_NAME}" "${TEST_FILE}" ${UTIL_FILES})
  target_link_libraries("${TEST_FILE_NAME}" PRIVATE Qt::Test GTest::gmock sane-core)
  add_test(NAME "${TEST_FILE_NAME}" COMMAND "${TEST_FILE_NAME}")

  add_dependencies(check "${TEST_FILE_NAME}")
endforeach()

# test-idle-reader exercises the pure-logic IdleReader, which has no platform
# dependencies. Compile it directly rather than linking the full (platform-specific)
# sane-idle static library.
target_sources(test-idle-reader PRIVATE ${CMAKE_SOURCE_DIR}/src/idle/idle-reader.cpp)

add_executable(
  test-pref-window test-pref-window.cpp ${CMAKE_SOURCE_DIR}/resources/index.qrc
)
target_link_libraries(test-pref-window PRIVATE Qt::Test sane-gui)
add_test(NAME test-pref-window COMMAND test-pref-window)
add_dependencies(check test-pref-window)

# Screenshot harness (not part of check target)
add_executable(
  test-screenshot test-screenshot.cpp ${CMAKE_SOURCE_DIR}/resources/index.qrc
)
target_link_libraries(test-screenshot PRIVATE Qt::Test sane-gui)

find_program(FAKETIME_EXECUTABLE faketime)
if(FAKETIME_EXECUTABLE)
  set(SCREENSHOT_FAKETIME_ENV "FAKETIME_DONT_FAKE_MONOTONIC=1")
  set(SCREENSHOT_FAKETIME_CMD ${FAKETIME_EXECUTABLE} -f "2026-11-28 14:00:00")
else()
  message(STATUS "faketime not found; screenshot target will use the system clock "
                 "(install libfaketime and reconfigure to freeze date/time)"
  )
  set(SCREENSHOT_FAKETIME_ENV)
  set(SCREENSHOT_FAKETIME_CMD)
endif()

add_custom_target(
  screenshot
  COMMAND
    ${CMAKE_COMMAND} -E env "QT_QPA_PLATFORM=offscreen:size=1920x1080"
    "QT_SCALE_FACTOR=2" "LC_ALL=C.UTF-8" "TZ=UTC"
    "XDG_DATA_HOME=${CMAKE_CURRENT_BINARY_DIR}/screenshot-data"
    "SCREENSHOT_DIR=${CMAKE_SOURCE_DIR}/screenshots" ${SCREENSHOT_FAKETIME_ENV}
    ${SCREENSHOT_FAKETIME_CMD} $<TARGET_FILE:test-screenshot>
  DEPENDS test-screenshot
)
