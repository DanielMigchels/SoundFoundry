execute_process(
    COMMAND git -C "${DPF_SOURCE_DIR}" apply --reverse --check "${PATCH_FILE}"
    RESULT_VARIABLE reverse_check
    OUTPUT_QUIET
    ERROR_QUIET
)

if(reverse_check EQUAL 0)
    return()
endif()

execute_process(
    COMMAND git -C "${DPF_SOURCE_DIR}" apply --check "${PATCH_FILE}"
    RESULT_VARIABLE forward_check
    ERROR_VARIABLE check_error
)
if(NOT forward_check EQUAL 0)
    message(FATAL_ERROR "The DPF runtime patch does not apply: ${check_error}")
endif()

execute_process(
    COMMAND git -C "${DPF_SOURCE_DIR}" apply "${PATCH_FILE}"
    RESULT_VARIABLE apply_result
    ERROR_VARIABLE apply_error
)
if(NOT apply_result EQUAL 0)
    message(FATAL_ERROR "Could not apply the DPF runtime patch: ${apply_error}")
endif()
