set(pythonExecutable "${RPSB_PLUGINFILE_PYTHON}")
if(NOT pythonExecutable)
    find_program(RPSB_PACKAGE_PYTHON NAMES python3 python)
    set(pythonExecutable "${RPSB_PACKAGE_PYTHON}")
endif()
if(NOT pythonExecutable)
    message(FATAL_ERROR "Python is required to determine the plugin version")
endif()

execute_process(
    COMMAND "${pythonExecutable}" "${CMAKE_CURRENT_SOURCE_DIR}/version.py" --print-version
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    OUTPUT_VARIABLE gitVersionRaw
    ERROR_VARIABLE gitVersionError
    RESULT_VARIABLE gitVersionResult
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
if(NOT gitVersionResult EQUAL 0)
    message(FATAL_ERROR "Could not determine the plugin version: ${gitVersionError}")
endif()
string(STRIP "${gitVersionRaw}" gitVersion)
if(gitVersion STREQUAL "")
    message(FATAL_ERROR "Could not determine the plugin version: version.py returned an empty value")
endif()

set(outputFile "${RPSB_PLUGINFILE_OUTPUT_DIR}/rp_soundboard_${gitVersion}.ts3_plugin")

message("Creating final plugin package in ${RPSB_PLUGINFILE_OUTPUT_DIR}")

execute_process(
    COMMAND "${CMAKE_COMMAND}" -E tar "cfv" "${outputFile}" --format=zip .
    WORKING_DIRECTORY "${CMAKE_INSTALL_PREFIX}"
)
