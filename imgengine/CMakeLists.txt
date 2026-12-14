cmake_minimum_required(VERSION 3.16)

# ============================================================
#  imgengine — High-Performance Kernel-Grade Image Engine
#  Unified build: core library + CLI + bench + plugin
# ============================================================

project(imgengine
    VERSION   1.0.0
    LANGUAGES C
)

include(CTest)
include(GNUInstallDirs)
find_package(Python3 REQUIRED COMPONENTS Interpreter)

# ── Standards ──────────────────────────────────────────────
# The default native-core profile is strict ISO C17. The public ABI headers
# remain C11-consumable; IMGENGINE_C11_COMPATIBILITY is a regression profile,
# not a shipping-standard override.
set(CMAKE_C_STANDARD            17)
set(CMAKE_C_STANDARD_REQUIRED   ON)
set(CMAKE_C_EXTENSIONS          OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS   ON)   # for clangd / analyzer

option(IMGENGINE_C11_COMPATIBILITY
       "Build the existing native core as a C11 compatibility regression"
       OFF)
if(IMGENGINE_C11_COMPATIBILITY)
    set(CMAKE_C_STANDARD 11)
    message(STATUS "[LANG] C11 compatibility regression profile (non-shipping)")
else()
    message(STATUS "[LANG] strict ISO C17 native-core profile")
endif()

# ── Architecture detection ─────────────────────────────────
if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|amd64|AMD64")
    set(IMGENGINE_ARCH      "x86_64")
    set(IMGENGINE_ARCH_DIR  "src/arch/x86_64")
    add_definitions(-DARCH_X86_64)
    message(STATUS "[ARCH] x86_64")
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64")
    set(IMGENGINE_ARCH      "aarch64")
    set(IMGENGINE_ARCH_DIR  "src/arch/aarch64")
    add_definitions(-DARCH_AARCH64)
    message(STATUS "[ARCH] aarch64")
else()
    set(IMGENGINE_ARCH      "scalar")
    set(IMGENGINE_ARCH_DIR  "src/arch/scalar")
    add_definitions(-DARCH_SCALAR)
    message(STATUS "[ARCH] scalar fallback")
endif()

# ── Feature flags ──────────────────────────────────────────
option(IMGENGINE_SANITIZE   "Enable ASAN + UBSAN"          OFF)
option(IMGENGINE_LTO        "Enable link-time optimization" ON)
option(IMGENGINE_SANDBOX    "Enable seccomp sandbox"        OFF)
option(IMGENGINE_BENCH      "Build latency benchmark"       ON)
option(IMGENGINE_PORTABLE_BASELINE "Build without optional SIMD instructions" OFF)
option(IMGENGINE_FUZZ "Build libFuzzer security targets (Clang only)" OFF)
option(IMGENGINE_COVERAGE "Build LLVM source-coverage instrumentation (Clang only)" OFF)

set(IMGENGINE_INSTRUMENTATION_COMPILE_FLAGS)
set(IMGENGINE_INSTRUMENTATION_LINK_FLAGS)
if(IMGENGINE_SANITIZE OR IMGENGINE_FUZZ)
    list(APPEND IMGENGINE_INSTRUMENTATION_COMPILE_FLAGS
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
    )
    list(APPEND IMGENGINE_INSTRUMENTATION_LINK_FLAGS -fsanitize=address,undefined)
endif()
if(IMGENGINE_COVERAGE)
    if(NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
        message(FATAL_ERROR "IMGENGINE_COVERAGE requires Clang/LLVM tools")
    endif()
    list(APPEND IMGENGINE_INSTRUMENTATION_COMPILE_FLAGS -fprofile-instr-generate -fcoverage-mapping)
    list(APPEND IMGENGINE_INSTRUMENTATION_LINK_FLAGS -fprofile-instr-generate -fcoverage-mapping)
endif()

# ── Compiler flags ─────────────────────────────────────────
set(IMGENGINE_COMMON_FLAGS
    -O3
    -fno-plt
    -fstrict-aliasing
    -fstack-protector-strong
    -D_FORTIFY_SOURCE=2
    -Wall
    -Wextra
    -Wshadow
    -Wformat=2
    -Werror=implicit-function-declaration
    -Werror=incompatible-pointer-types
)

if(IMGENGINE_PORTABLE_BASELINE AND CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|amd64|AMD64")
    list(APPEND IMGENGINE_COMMON_FLAGS -march=x86-64)
else()
    list(APPEND IMGENGINE_COMMON_FLAGS -march=native)
endif()

if(IMGENGINE_PORTABLE_BASELINE)
    add_definitions(-DIMGENGINE_PORTABLE_BASELINE=1)
endif()

if(IMGENGINE_LTO)
    list(APPEND IMGENGINE_COMMON_FLAGS -flto -Werror)
    # list(APPEND IMGENGINE_COMMON_FLAGS -flto -Werror) This line must be uncommented in future
    set(CMAKE_EXE_LINKER_FLAGS    "${CMAKE_EXE_LINKER_FLAGS} -flto")
    set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -flto")
endif()

if(IMGENGINE_SANITIZE)
    list(APPEND IMGENGINE_COMMON_FLAGS
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
    )
endif()

if(IMGENGINE_SANDBOX)
    add_definitions(-DIMG_SANDBOX_ENABLED)
endif()

# ── Dependencies ───────────────────────────────────────────
find_package(Threads REQUIRED)

# 1. Try to find the library on the system first
find_path(TURBOJPEG_INCLUDE NAMES turbojpeg.h)
find_library(TURBOJPEG_LIB  NAMES turbojpeg)

if(NOT TURBOJPEG_LIB OR NOT TURBOJPEG_INCLUDE)
    message(STATUS "[IO] libturbojpeg not found — downloading and building from source...")
    
    include(ExternalProject)
    set(TURBOJPEG_EXTERNAL_SOURCE_DIR "${CMAKE_BINARY_DIR}/_deps/libjpeg-turbo-src")
    set(TURBOJPEG_EXTERNAL_BINARY_DIR "${CMAKE_BINARY_DIR}/_deps/libjpeg-turbo-build")
    set(TURBOJPEG_EXTERNAL_LIBRARY "${TURBOJPEG_EXTERNAL_BINARY_DIR}/libturbojpeg.a")
    ExternalProject_Add(libjpeg-turbo-external
        GIT_REPOSITORY https://github.com/libjpeg-turbo/libjpeg-turbo.git
        GIT_TAG 3.0.2
        SOURCE_DIR "${TURBOJPEG_EXTERNAL_SOURCE_DIR}"
        BINARY_DIR "${TURBOJPEG_EXTERNAL_BINARY_DIR}"
        CMAKE_ARGS
            -DENABLE_SHARED=OFF
            -DENABLE_STATIC=ON
            -DWITH_SIMD=ON
            -DWITH_JAVA=OFF
            -DWITH_TESTS=OFF
            -DWITH_TOOLS=OFF
        BUILD_BYPRODUCTS "${TURBOJPEG_EXTERNAL_LIBRARY}"
        INSTALL_COMMAND ""
    )
    add_library(turbojpeg_external STATIC IMPORTED GLOBAL)
    set_target_properties(turbojpeg_external PROPERTIES
        IMPORTED_LOCATION "${TURBOJPEG_EXTERNAL_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${TURBOJPEG_EXTERNAL_SOURCE_DIR};${TURBOJPEG_EXTERNAL_BINARY_DIR}"
    )
    add_dependencies(turbojpeg_external libjpeg-turbo-external)
    set(TURBOJPEG_LIB turbojpeg_external)
    set(TURBOJPEG_INCLUDE "${TURBOJPEG_EXTERNAL_SOURCE_DIR};${TURBOJPEG_EXTERNAL_BINARY_DIR}")
else()
    message(STATUS "[IO] Found system turbojpeg: ${TURBOJPEG_LIB}")
endif()

# ── Linkage ────────────────────────────────────────────────
# Now you can use ${TURBOJPEG_LIB} safely in target_link_libraries


find_library(NUMA_LIB  numa)
find_library(URING_LIB uring)
find_library(MATH_LIB  m)

# ── Include paths ──────────────────────────────────────────
set(IMGENGINE_INCLUDES
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/api/v1
    ${CMAKE_SOURCE_DIR}/third_party
    ${TURBOJPEG_INCLUDE}
)

# ── Library source lists (explicit — no GLOB_RECURSE) ──────

set(SOURCES_API
    src/api/api.c
    src/api/api_decode_secure.c
    src/api/api_encoded.c
    src/api/api_file_mmap.c
    src/api/api_init.c
    src/api/api_init_engine.c
    src/api/api_init_sandbox.c
    src/api/api_init_rollback.c
    src/api/api_init_rollback_workers.c
    src/api/api_init_workers.c
    src/api/api_init_task_queue.c
    src/api/api_init_worker_prepare.c
    src/api/api_init_reset_engine.c
    src/api/api_init_reset_worker_state.c
    src/api/api_init_reset_task_state.c
    src/api/api_init_reset_engine_state.c
    src/api/api_lifecycle.c
    src/api/api_job_begin.c
    src/api/api_job_decode_input.c
    src/api/api_job_finish_stage.c
    src/api/api_job_init_ctx.c
    src/api/api_job_load_input.c
    src/api/api_job_release_input.c
    src/api/api_job_prepare_render_stage.c
    src/api/api_job_finish_output.c
    src/api/api_job_finish_output_file.c
    src/api/api_job_finish_output_pdf.c
    src/api/api_job_postfx.c
    src/api/api_job_render_output.c
    src/api/api_job_run_rgb24.c
    src/api/api_job_write_buffer.c
    src/api/api_job_run.c
    src/api/api_job_run_raw.c
    src/api/api_pdf_output.c
    src/api/api_task_submit.c
    src/api/api_process_common.c
    src/api/api_process_fast.c
    src/api/api_process_fast_decode.c
    src/api/api_process_fast_pipeline.c
    src/api/api_process_fast_validate.c
    src/api/api_process_raw.c
    src/api/api_process_raw_decode.c
    src/api/api_process_raw_encode.c
    src/api/api_process_raw_free_buffer.c
    src/api/api_process_raw_prepare.c
    src/api/api_process_raw_execute.c
    src/api/api_process_raw_validate.c
    src/api/api_shutdown.c
    src/api/api_shutdown_globals.c
    src/api/api_shutdown_workers.c
    src/api/api_state.c
    src/api/api_process.c
    src/api/api_benchmark_hot.c
    src/api/api_job.c
)

set(SOURCES_CORE
    src/core/batch_builder.c
    src/core/buffer_lifecycle.c
    src/core/config.c
    src/core/context.c
    src/core/context_create.c
    src/core/context_destroy.c
    # src/core/img_pipeline.c -- MOVED to src/pipeline/pipeline_executor.c
)

set(SOURCES_HOT
    src/hot/batch_exec.c
    src/hot/pipeline_exec.c
)

set(SOURCES_COLD
    src/cold/debug.c
    src/cold/error.c
    src/cold/pipeline_compiled.c
    src/cold/validation.c
)

set(SOURCES_PIPELINE
    src/pipeline/canvas.c
    src/pipeline/canvas_alloc_buffer.c
    src/pipeline/canvas_fill_background.c
    src/pipeline/canvas_free_buffer.c
    src/pipeline/canvas_geometry.c
    src/pipeline/layout_grid.c
    src/pipeline/layout_grid_alloc_cells.c
    src/pipeline/layout_grid_place_cells.c
    src/pipeline/layout_grid_prepare_scaled.c
    src/pipeline/layout_render_private.c
    src/pipeline/layout_crop_geometry.c
    src/pipeline/layout_prepare_fill.c
    src/pipeline/layout_prepare_fill_commit.c
    src/pipeline/layout_prepare_fit.c
    src/pipeline/layout_prepare_fit_commit.c
    src/pipeline/layout_resize.c
    src/pipeline/layout_resize_bilinear.c
    src/pipeline/layout_resize_resample_bilinear.c
    src/pipeline/layout_resize_validate_alloc.c
    src/pipeline/layout.c
    src/pipeline/bleed.c
    src/pipeline/crop_marks.c
    src/pipeline/engine.c
    src/pipeline/fused_dispatch.c
    src/pipeline/jump_table_init.c
    src/pipeline/jump_table_register.c
    src/pipeline/jump_table_reset.c
    src/pipeline/jump_table_select_resize_avx2.c
    src/pipeline/jump_table_select_resize_avx512.c
    src/pipeline/jump_table_select_resize_scalar.c
    src/pipeline/jump_table_select_resize.c
    src/pipeline/fused_kernels.c
    src/pipeline/fused_registry.c
    src/pipeline/hardware_registry.c
    src/pipeline/jump_table.c
    src/pipeline/pipeline_fuse_exec_avx2.c
    src/pipeline/pipeline_fuse_exec_scalar.c
    src/pipeline/pipeline_fuse_execute_batch.c
    src/pipeline/pipeline_build.c
    src/pipeline/pipeline_fuse.c
    src/pipeline/pipeline_fuse_state.c
    src/pipeline/border.c
    src/pipeline/dispatch.c
    src/pipeline/pipeline_fuse_exec.c
    src/pipeline/pipeline_fuse_select.c
    src/pipeline/pipeline_executor.c
)

# Option: enable/disable DSL -> C codegen
option(IMGENGINE_ENABLE_DSL_CODEGEN "Enable DSL -> C codegen for pipelines" ON)

if(IMGENGINE_ENABLE_DSL_CODEGEN)
    # Auto-generate pipelines from DSL (creates src/pipeline/generated.c)
    # corebases present in /include/pipeline/job_presets.h and job_templates.h
    add_custom_command(
        OUTPUT ${CMAKE_SOURCE_DIR}/src/pipeline/generated.c
        COMMENT "Generate pipeline source from DSL"
    )
    list(APPEND SOURCES_PIPELINE ${CMAKE_SOURCE_DIR}/src/pipeline/generated.c)
else()
    # If codegen disabled but generated.c exists in tree, include it so builds don't break
    if(EXISTS ${CMAKE_SOURCE_DIR}/src/pipeline/generated.c)
        list(APPEND SOURCES_PIPELINE ${CMAKE_SOURCE_DIR}/src/pipeline/generated.c)
    endif()
endif()

set(SOURCES_MEMORY
    src/memory/arena_alloc.c
    src/memory/arena_alloc_aligned.c
    src/memory/arena.c
    src/memory/arena_create.c
    src/memory/hugepage.c
    src/memory/numa.c
    src/memory/slab_create.c
    src/memory/slab.c
    src/memory/slab_block_size.c
    src/memory/slab_destroy.c
    src/memory/slab_hot.c
    src/memory/slab_lifecycle.c
    src/memory/arena_reset.c
    src/memory/arena_destroy.c
)

set(SOURCES_RUNTIME
    src/runtime/affinity.c
    src/runtime/cluster_registry.c
    src/runtime/exec_router.c
    src/runtime/plugin_loader.c
    src/runtime/plugin_loader_descriptor.c
    src/runtime/plugin_loader_range.c
    src/runtime/scheduler_destroy.c
    src/runtime/scheduler_init.c
    src/runtime/scheduler_submit.c
    src/runtime/queue_create.c
    src/runtime/queue_destroy.c
    src/runtime/queue_mpmc.c
    src/runtime/queue_mpmc_destroy.c
    src/runtime/queue_mpmc_init.c
    src/runtime/queue_mpmc_pop.c
    src/runtime/queue_mpmc_push.c
    src/runtime/queue_pop.c
    src/runtime/queue_spsc.c
    src/runtime/queue_push.c
    src/runtime/rpc_client_close.c
    src/runtime/rpc_client_connect.c
    src/runtime/rpc_client_open.c
    src/runtime/rpc_client_recv_response.c
    src/runtime/rpc_client_send.c
    src/runtime/rpc_client_send_request.c
    src/runtime/rpc_server.c
    src/runtime/rpc_server_client.c
    src/runtime/rpc_server_accept.c
    src/runtime/rpc_server_close.c
    src/runtime/rpc_server_io.c
    src/runtime/rpc_server_open.c
    src/runtime/scheduler.c
    src/runtime/benchmark_hot.c
    src/runtime/job_finish_stage.c
    src/runtime/job_postfx.c
    src/runtime/job_prepare_render_stage.c
    src/runtime/job_run_compiled_pipeline.c
    src/runtime/raw_buffer_release.c
    src/runtime/template_registry.c
    src/runtime/worker.c
    src/runtime/worker_control.c
    src/runtime/worker_init.c
    src/runtime/worker_loop.c
)

set(SOURCES_IO
    src/io/decoder/decoder_entry.c
    src/io/decoder/decoder_dispatch.c
    src/io/decoder/png_decoder.c
    src/io/decoder/stb_bridge.c
    src/io/decoder/streaming_decoder.c
    src/io/decoder/streaming_decoder_core.c
    src/io/encoder/encoder_entry.c
    src/io/encoder/jpeg_encoder.c
    src/io/encoder/pdf_encoder.c
    src/io/vfs/http_stream.c
    src/io/vfs/memory_stream.c
    src/io/vfs/posix_io.c
    src/io/io_register.c
    # src/io/vfs/s3_adapter.c
)

set(SOURCES_STARTUP
    src/startup/engine_init.c
    src/startup/engine_init_caps.c
    src/startup/engine_init_compute.c
    src/startup/engine_init_reset.c
    src/startup/engine_init_sandbox.c
    src/startup/engine_init_plugins_and_io.c
    src/startup/engine_init_subsystems.c
)

set(SOURCES_SECURITY
    src/security/fuzz_hooks.c
    src/security/input_validator.c
    src/security/sandbox_apply.c
    src/security/sandbox_build.c
    src/security/sandbox.c
)

set(SOURCES_OBSERVABILITY
    src/observability/binlog.c
    src/observability/binlog_lifecycle.c
    src/observability/binlog_state.c
    src/observability/binlog_write.c
    src/observability/logger.c
    src/observability/logger_clear_ring.c
    src/observability/logger_init_ring.c
    src/observability/logger_lifecycle.c
    src/observability/logger_loop.c
    src/observability/logger_ring.c
    src/observability/logger_start_thread.c
    src/observability/logger_stop_thread.c
    src/observability/metrics.c
    src/observability/profiler.c
    src/observability/tracing.c
    src/observability/logger_write.c
)

set(SOURCES_PLUGINS
    src/plugins/plugin_crop.c
    src/plugins/plugin_grayscale.c
    src/plugins/plugin_registry.c
    src/plugins/plugin_registry_range.c
    src/plugins/plugin_registry_register.c
    src/plugins/plugin_registry_validate.c
)

set(SOURCES_ARCH_X86
    src/arch/x86_64/avx2/blit_avx2.c
    src/arch/x86_64/scalar/color_scalar.c
    src/arch/x86_64/scalar/resize_scalar.c
    src/arch/x86_64/cpu_detect.c
)

if(IMGENGINE_PORTABLE_BASELINE)
    list(APPEND SOURCES_ARCH_X86 src/arch/x86_64/scalar/simd_disabled_stubs.c)
else()
    list(APPEND SOURCES_ARCH_X86
        src/arch/x86_64/avx2/color_avx2.c
        src/arch/x86_64/avx2/fused_resize_color_norm_avx2.c
        src/arch/x86_64/avx2/resize_avx2.c
        src/arch/x86_64/avx2/resize_fused_avx2.c
        src/arch/x86_64/avx2/resize_h_avx2.c
        src/arch/x86_64/avx2/resize_v_avx2.c
        src/arch/x86_64/avx512/avx512.c
    )
endif()

set(SOURCES_THIRD_PARTY
    src/third_party/stb/stb_image_impl.c
)

# ── Combine all library sources ────────────────────────────
set(IMGENGINE_LIB_SOURCES
    ${SOURCES_API}
    ${SOURCES_CORE}
    ${SOURCES_HOT}
    ${SOURCES_COLD}
    ${SOURCES_PIPELINE}
    ${SOURCES_MEMORY}
    ${SOURCES_RUNTIME}
    ${SOURCES_IO}
    ${SOURCES_STARTUP}
    ${SOURCES_SECURITY}
    ${SOURCES_OBSERVABILITY}
    ${SOURCES_PLUGINS}
    ${SOURCES_ARCH_X86}
    ${SOURCES_THIRD_PARTY}
)

# ── Shared library ─────────────────────────────────────────
add_library(imgengine_internal STATIC ${IMGENGINE_LIB_SOURCES})
target_include_directories(imgengine_internal PRIVATE ${IMGENGINE_INCLUDES})
target_compile_options(imgengine_internal PRIVATE ${IMGENGINE_COMMON_FLAGS} ${IMGENGINE_INSTRUMENTATION_COMPILE_FLAGS})
target_link_libraries(imgengine_internal PUBLIC ${TURBOJPEG_LIB} PRIVATE Threads::Threads)
if(MATH_LIB)
    target_link_libraries(imgengine_internal PRIVATE ${MATH_LIB})
endif()
if(NUMA_LIB)
    target_link_libraries(imgengine_internal PRIVATE ${NUMA_LIB})
endif()

add_library(imgengine SHARED ${IMGENGINE_LIB_SOURCES} src/api/imgengine_v1.c src/api/imgengine_v2_layout.c src/api/imgengine_v2_sheet.c)
set_target_properties(imgengine PROPERTIES VERSION ${PROJECT_VERSION} SOVERSION 1)

target_include_directories(imgengine PUBLIC ${IMGENGINE_INCLUDES})
target_compile_options(imgengine PRIVATE ${IMGENGINE_COMMON_FLAGS} ${IMGENGINE_INSTRUMENTATION_COMPILE_FLAGS})
target_link_options(imgengine PRIVATE ${IMGENGINE_INSTRUMENTATION_LINK_FLAGS})
if(UNIX AND NOT APPLE)
    target_link_options(imgengine PRIVATE "-Wl,--version-script=${CMAKE_CURRENT_SOURCE_DIR}/cmake/libimgengine.map")
endif()

target_link_libraries(imgengine
    PUBLIC  ${TURBOJPEG_LIB}
    PRIVATE Threads::Threads
)
if(MATH_LIB)
    target_link_libraries(imgengine PRIVATE ${MATH_LIB})
endif()
if(NUMA_LIB)
    target_link_libraries(imgengine PRIVATE ${NUMA_LIB})
endif()
if(IMGENGINE_SANITIZE)
    target_link_libraries(imgengine PRIVATE -fsanitize=address,undefined)
endif()

# ── Dynamic plugin (loadable) ──────────────────────────────
add_library(plugin_resize SHARED src/plugins/plugin_resize.c)
target_include_directories(plugin_resize PRIVATE ${IMGENGINE_INCLUDES})
target_compile_options(plugin_resize PRIVATE ${IMGENGINE_COMMON_FLAGS})

# ── CLI executable ─────────────────────────────────────────
add_executable(imgengine_cli
    src/cmd/imgengine/main.c
    src/cmd/imgengine/args_parse_defaults.c
    src/cmd/imgengine/args_parse_finalize.c
    src/cmd/imgengine/args_parse_float.c
    src/cmd/imgengine/args_parse_mode.c
    src/cmd/imgengine/args_parse.c
    src/cmd/imgengine/args_parse_options.c
    src/cmd/imgengine/args_parse_options_io.c
    src/cmd/imgengine/args_parse_options_input.c
    src/cmd/imgengine/args_parse_options_layout.c
    src/cmd/imgengine/args_parse_options_photo.c
    src/cmd/imgengine/args_parse_options_print.c
    src/cmd/imgengine/args_parse_u32.c
    src/cmd/imgengine/args_usage_header.c
    src/cmd/imgengine/args_usage_examples.c
    src/cmd/imgengine/args_usage_layout.c
    src/cmd/imgengine/args_usage_options.c
    src/cmd/imgengine/args_usage_options_input.c
    src/cmd/imgengine/args_usage_options_layout.c
    src/cmd/imgengine/args_usage_options_photo.c
    src/cmd/imgengine/args_usage_options_print.c
    src/cmd/imgengine/args_usage_options_runtime.c
    src/cmd/imgengine/args_usage_section.c
    src/cmd/imgengine/args_usage.c
    src/cmd/imgengine/job_builder.c
    src/cmd/imgengine/io_uring_engine.c
)
target_include_directories(imgengine_cli PRIVATE ${IMGENGINE_INCLUDES})
target_compile_options(imgengine_cli PRIVATE ${IMGENGINE_COMMON_FLAGS})
target_link_libraries(imgengine_cli PRIVATE imgengine_internal)
if(URING_LIB)
    target_link_libraries(imgengine_cli PRIVATE ${URING_LIB})
endif()
if(IMGENGINE_SANITIZE)
    target_link_libraries(imgengine_cli PRIVATE -fsanitize=address,undefined)
endif()

install(TARGETS imgengine imgengine_cli
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(TARGETS plugin_resize
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}/imgengine/plugins
    RUNTIME DESTINATION ${CMAKE_INSTALL_LIBDIR}/imgengine/plugins
)
install(DIRECTORY include/imgengine DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(FILES packaging/README.txt DESTINATION .)

# -- Stable public ABI consumer tests ---------------------------------------
add_executable(test_abi_public_consumer tests/abi/test_public_consumer.c)
target_include_directories(test_abi_public_consumer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(test_abi_public_consumer PRIVATE imgengine Threads::Threads)
if(IMGENGINE_SANITIZE)
    target_link_libraries(test_abi_public_consumer PRIVATE -fsanitize=address,undefined)
endif()
add_executable(test_abi_compatibility tests/abi/test_abi_compatibility.c)
target_include_directories(test_abi_compatibility PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(test_abi_compatibility PRIVATE imgengine)
add_executable(test_abi_real_image_consumer tests/abi/test_real_image_consumer.c)
target_include_directories(test_abi_real_image_consumer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(test_abi_real_image_consumer PRIVATE imgengine)
if(IMGENGINE_SANITIZE)
    target_link_libraries(test_abi_compatibility PRIVATE -fsanitize=address,undefined)
    target_link_libraries(test_abi_real_image_consumer PRIVATE -fsanitize=address,undefined)
    set(IMGENGINE_ABI_EXTERNAL_SANITIZE_FLAGS "-fsanitize=address,undefined")
else()
    set(IMGENGINE_ABI_EXTERNAL_SANITIZE_FLAGS "")
endif()
if(BUILD_TESTING)
    add_test(NAME abi_public_consumer COMMAND test_abi_public_consumer)
    add_test(NAME abi_compatibility COMMAND test_abi_compatibility)
    add_test(NAME abi_installed_consumer
        COMMAND bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/abi/installed_consumer.sh
                ${CMAKE_BINARY_DIR} ${CMAKE_CURRENT_SOURCE_DIR}
                ${IMGENGINE_ABI_EXTERNAL_SANITIZE_FLAGS})
    add_test(NAME abi_exports
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/scripts/check_exported_symbols.py
                --library $<TARGET_FILE:imgengine>)
endif()

# ── Latency benchmark ──────────────────────────────────────
if(IMGENGINE_BENCH)
    add_executable(scheduler_c_baseline_bench tests/benchmark/scheduler_c_baseline_bench.c)
    target_include_directories(scheduler_c_baseline_bench PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
    target_compile_options(scheduler_c_baseline_bench PRIVATE ${IMGENGINE_COMMON_FLAGS})
    target_link_libraries(scheduler_c_baseline_bench PRIVATE imgengine Threads::Threads)

    add_executable(bench_lat src/cmd/bench/lat_bench.c)
    target_include_directories(bench_lat PRIVATE ${IMGENGINE_INCLUDES})
    target_compile_options(bench_lat PRIVATE ${IMGENGINE_COMMON_FLAGS})
    target_link_libraries(bench_lat PRIVATE imgengine_internal)
    if(IMGENGINE_SANITIZE)
        target_link_libraries(bench_lat PRIVATE -fsanitize=address,undefined)
    endif()

    add_executable(decoder_bench src/cmd/bench/decoder_bench.c)
    target_include_directories(decoder_bench PRIVATE ${IMGENGINE_INCLUDES})
    target_compile_options(decoder_bench PRIVATE ${IMGENGINE_COMMON_FLAGS})
    target_link_libraries(decoder_bench PRIVATE imgengine_internal)
    if(IMGENGINE_SANITIZE)
        target_link_libraries(decoder_bench PRIVATE -fsanitize=address,undefined)
    endif()

    # add_executable(imgengine_cli_bench src/cmd/bench/cli_bench.c)
    # target_include_directories(imgengine_cli_bench PRIVATE ${IMGENGINE_INCLUDES})
    # target_compile_options(imgengine_cli_bench PRIVATE ${IMGENGINE_COMMON_FLAGS})
    # target_link_libraries(imgengine_cli_bench PRIVATE imgengine Threads::Threads)
    # if(IMGENGINE_SANITIZE)
    #     target_link_libraries(imgengine_cli_bench PRIVATE -fsanitize=address,undefined)
    # endif()
endif()
# ── Verify generated pipelines test ─────────────────────────
add_executable(verify_generated_registration src/tests/verify_generated_registration.c)
target_include_directories(verify_generated_registration PRIVATE ${IMGENGINE_INCLUDES})
target_compile_options(verify_generated_registration PRIVATE ${IMGENGINE_COMMON_FLAGS})
target_link_libraries(verify_generated_registration PRIVATE imgengine_internal)
if(IMGENGINE_SANITIZE)
    target_link_libraries(verify_generated_registration PRIVATE -fsanitize=address,undefined)
endif()
if(BUILD_TESTING)
    add_test(NAME verify_generated_registration COMMAND verify_generated_registration)
endif()

# Only the oracle uses C23. The production counter stays in imgengine_internal.
option(IMGENGINE_C23_RESERVATION_TEST "Compare C17 reservations with C23 checked arithmetic" OFF)
if(IMGENGINE_C23_RESERVATION_TEST)
    if(CMAKE_VERSION VERSION_LESS 3.21 OR NOT BUILD_TESTING OR IMGENGINE_C11_COMPATIBILITY)
        message(FATAL_ERROR "C23 oracle requires CMake 3.21+, BUILD_TESTING and the C17 core")
    endif()
    include(CheckCSourceCompiles)
    function(check_reservation_oracle)
        set(CMAKE_C_STANDARD 23)
        check_c_source_compiles("
            #include <stddef.h>
            #include <stdckdint.h>
            #if __STDC_VERSION__ < 202311L
            #error Requires C23
            #endif
            int main(void) {
                size_t out;
                return ckd_add(&out, 1u, 2u) || ckd_sub(&out, 2u, 1u);
            }" IMGENGINE_HAS_C23_CHECKED_ARITHMETIC)
        if(NOT IMGENGINE_HAS_C23_CHECKED_ARITHMETIC)
            message(FATAL_ERROR "C23 oracle requires C23 with stdckdint.h, ckd_add and ckd_sub")
        endif()
    endfunction()
    check_reservation_oracle()
    add_executable(test_c23_reservation src/tests/test_c23_reservation.c)
    set_property(TARGET test_c23_reservation PROPERTY C_STANDARD 23)
    target_include_directories(test_c23_reservation PRIVATE ${IMGENGINE_INCLUDES})
    target_compile_options(test_c23_reservation PRIVATE ${IMGENGINE_COMMON_FLAGS} ${IMGENGINE_INSTRUMENTATION_COMPILE_FLAGS})
    target_link_libraries(test_c23_reservation PRIVATE imgengine_internal)
    target_link_options(test_c23_reservation PRIVATE ${IMGENGINE_INSTRUMENTATION_LINK_FLAGS})
    add_test(NAME c23_reservation COMMAND test_c23_reservation)
endif()

add_executable(test_safety_boundaries src/tests/test_safety_boundaries.c)
target_include_directories(test_safety_boundaries PRIVATE ${IMGENGINE_INCLUDES})
target_compile_options(test_safety_boundaries PRIVATE ${IMGENGINE_COMMON_FLAGS})
target_link_libraries(test_safety_boundaries PRIVATE imgengine_internal)
if(IMGENGINE_SANITIZE)
    target_link_libraries(test_safety_boundaries PRIVATE -fsanitize=address,undefined)
endif()

if(BUILD_TESTING)
    add_test(NAME safety_boundaries COMMAND test_safety_boundaries)
endif()

add_executable(test_layout_properties src/tests/test_layout_properties.c)
target_include_directories(test_layout_properties PRIVATE ${IMGENGINE_INCLUDES})
target_compile_options(test_layout_properties PRIVATE ${IMGENGINE_COMMON_FLAGS})
target_link_libraries(test_layout_properties PRIVATE imgengine_internal)
if(IMGENGINE_SANITIZE)
    target_link_libraries(test_layout_properties PRIVATE -fsanitize=address,undefined)
endif()
if(BUILD_TESTING)
    add_test(NAME layout_properties COMMAND test_layout_properties)
endif()

# Link the built-in grayscale descriptor directly into this executable. Static
# archives otherwise need not retain section-only plugin descriptors, whereas
# the shared production library contains the descriptor. This lets the test
# exercise the real registration scan and override sequence.
add_executable(test_resize_kernel_equivalence
    src/tests/test_resize_kernel_equivalence.c
    src/plugins/plugin_grayscale.c
)
target_include_directories(test_resize_kernel_equivalence PRIVATE ${IMGENGINE_INCLUDES})
target_compile_options(test_resize_kernel_equivalence PRIVATE ${IMGENGINE_COMMON_FLAGS})
target_link_libraries(test_resize_kernel_equivalence PRIVATE imgengine_internal)
if(IMGENGINE_SANITIZE)
    target_link_libraries(test_resize_kernel_equivalence PRIVATE -fsanitize=address,undefined)
endif()
if(BUILD_TESTING)
    add_test(NAME resize_kernel_equivalence COMMAND test_resize_kernel_equivalence)
endif()

add_executable(test_layout_render_private src/tests/test_layout_render_private.c)
target_include_directories(test_layout_render_private PRIVATE ${IMGENGINE_INCLUDES})
target_compile_options(test_layout_render_private PRIVATE ${IMGENGINE_COMMON_FLAGS})
target_link_libraries(test_layout_render_private PRIVATE imgengine_internal)
if(IMGENGINE_SANITIZE)
    target_link_libraries(test_layout_render_private PRIVATE -fsanitize=address,undefined)
endif()
if(BUILD_TESTING)
    add_test(NAME layout_render_private COMMAND test_layout_render_private)
endif()

add_executable(test_layout_crop_geometry src/tests/test_layout_crop_geometry.c)
target_include_directories(test_layout_crop_geometry PRIVATE ${IMGENGINE_INCLUDES})
target_compile_options(test_layout_crop_geometry PRIVATE ${IMGENGINE_COMMON_FLAGS})
target_link_libraries(test_layout_crop_geometry PRIVATE imgengine_internal)
if(IMGENGINE_SANITIZE)
    target_link_libraries(test_layout_crop_geometry PRIVATE -fsanitize=address,undefined)
endif()
if(BUILD_TESTING)
    add_test(NAME layout_crop_geometry COMMAND test_layout_crop_geometry)
endif()

add_executable(test_bounded_encoder src/tests/test_bounded_encoder.c)
target_include_directories(test_bounded_encoder PRIVATE ${IMGENGINE_INCLUDES})
target_compile_options(test_bounded_encoder PRIVATE ${IMGENGINE_COMMON_FLAGS})
target_link_libraries(test_bounded_encoder PRIVATE imgengine_internal)
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_link_options(test_bounded_encoder PRIVATE -Wl,--wrap=malloc)
endif()
if(IMGENGINE_SANITIZE)
    target_link_libraries(test_bounded_encoder PRIVATE -fsanitize=address,undefined)
endif()
if(BUILD_TESTING)
    add_test(NAME bounded_encoder COMMAND test_bounded_encoder)
endif()

add_executable(test_borrowed_input_ownership src/tests/test_borrowed_input_ownership.c)
target_include_directories(test_borrowed_input_ownership PRIVATE ${IMGENGINE_INCLUDES})
target_compile_options(test_borrowed_input_ownership PRIVATE ${IMGENGINE_COMMON_FLAGS})
target_link_libraries(test_borrowed_input_ownership PRIVATE imgengine_internal)
if(IMGENGINE_SANITIZE)
    target_link_libraries(test_borrowed_input_ownership PRIVATE -fsanitize=address,undefined)
endif()
if(BUILD_TESTING)
    add_test(NAME borrowed_input_ownership COMMAND test_borrowed_input_ownership)
endif()

add_executable(test_scheduler_shutdown src/tests/test_scheduler_shutdown.c)
target_include_directories(test_scheduler_shutdown PRIVATE ${IMGENGINE_INCLUDES})
target_compile_options(test_scheduler_shutdown PRIVATE ${IMGENGINE_COMMON_FLAGS})
target_link_libraries(test_scheduler_shutdown PRIVATE imgengine_internal Threads::Threads)
if(IMGENGINE_SANITIZE)
    target_link_libraries(test_scheduler_shutdown PRIVATE -fsanitize=address,undefined)
endif()
if(BUILD_TESTING)
    add_test(NAME scheduler_shutdown COMMAND test_scheduler_shutdown)
endif()

add_executable(test_allocator_queue_ownership src/tests/test_allocator_queue_ownership.c)
target_include_directories(test_allocator_queue_ownership PRIVATE ${IMGENGINE_INCLUDES})
target_compile_options(test_allocator_queue_ownership PRIVATE ${IMGENGINE_COMMON_FLAGS})
target_link_libraries(test_allocator_queue_ownership PRIVATE imgengine_internal Threads::Threads)
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_definitions(test_allocator_queue_ownership PRIVATE IMGENGINE_ALLOCATOR_FAILURE_TEST=1)
    target_link_options(test_allocator_queue_ownership PRIVATE
        -Wl,--wrap=malloc -Wl,--wrap=calloc -Wl,--wrap=aligned_alloc)
endif()
if(IMGENGINE_SANITIZE)
    target_link_libraries(test_allocator_queue_ownership PRIVATE -fsanitize=address,undefined)
endif()
if(BUILD_TESTING)
    add_test(NAME allocator_queue_ownership COMMAND test_allocator_queue_ownership)
endif()

add_executable(test_abi_sheet_consumer tests/abi/test_sheet_consumer.c)
target_include_directories(test_abi_sheet_consumer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(test_abi_sheet_consumer PRIVATE imgengine)
if(IMGENGINE_SANITIZE)
    target_link_libraries(test_abi_sheet_consumer PRIVATE -fsanitize=address,undefined)
endif()
if(BUILD_TESTING)
    add_test(NAME abi_sheet_consumer COMMAND test_abi_sheet_consumer)
endif()

add_executable(test_abi_borrowed_input_ownership tests/abi/test_borrowed_input_ownership.c)
target_include_directories(test_abi_borrowed_input_ownership PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(test_abi_borrowed_input_ownership PRIVATE imgengine)
if(IMGENGINE_SANITIZE)
    target_link_libraries(test_abi_borrowed_input_ownership PRIVATE -fsanitize=address,undefined)
endif()
if(BUILD_TESTING)
    add_test(NAME abi_borrowed_input_ownership COMMAND test_abi_borrowed_input_ownership)
endif()

if(IMGENGINE_SANDBOX)
    add_executable(test_sandbox_lifecycle src/tests/test_sandbox_lifecycle.c)
    target_include_directories(test_sandbox_lifecycle PRIVATE ${IMGENGINE_INCLUDES})
    target_compile_options(test_sandbox_lifecycle PRIVATE ${IMGENGINE_COMMON_FLAGS})
    target_link_libraries(test_sandbox_lifecycle PRIVATE imgengine_internal)
    if(IMGENGINE_SANITIZE)
        target_link_libraries(test_sandbox_lifecycle PRIVATE -fsanitize=address,undefined)
    endif()
    if(BUILD_TESTING)
        add_test(NAME sandbox_lifecycle COMMAND test_sandbox_lifecycle)
    endif()
endif()

if(IMGENGINE_FUZZ)
    if(NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
        message(FATAL_ERROR "IMGENGINE_FUZZ requires Clang/libFuzzer")
    endif()
    # Guide mutations using decoder branches as well as the harness itself.
    target_compile_options(imgengine_internal PRIVATE -fsanitize=fuzzer-no-link -fno-sanitize-recover=undefined)
    add_executable(fuzz_input_validator tests/fuzz/target_input_validator.c src/security/input_validator.c)
    target_include_directories(fuzz_input_validator PRIVATE ${IMGENGINE_INCLUDES})
    target_compile_options(fuzz_input_validator PRIVATE -fsanitize=fuzzer,address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer)
    target_link_options(fuzz_input_validator PRIVATE -fsanitize=fuzzer,address,undefined)

    add_executable(fuzz_decoder tests/fuzz/target_decoder.c)
    target_include_directories(fuzz_decoder PRIVATE ${IMGENGINE_INCLUDES})
    target_compile_options(fuzz_decoder PRIVATE -fsanitize=fuzzer,address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer)
    target_link_libraries(fuzz_decoder PRIVATE imgengine_internal)
    target_link_options(fuzz_decoder PRIVATE -fsanitize=fuzzer,address,undefined)
endif()

# ── Regression test: progressive and CMYK JPEG ───────────────
add_custom_target(regression_progressive
    COMMAND ${CMAKE_COMMAND} -DSOURCE_SCRIPT:FILEPATH=${CMAKE_SOURCE_DIR}/tests/regression/progressive_regression.sh -DNORMALIZED_SCRIPT:FILEPATH=${CMAKE_BINARY_DIR}/regression_scripts/progressive_regression.sh -P ${CMAKE_SOURCE_DIR}/tests/regression/normalize_script.cmake
    COMMAND ${CMAKE_COMMAND} -E env IMGENGINE_SOURCE_DIR=${CMAKE_SOURCE_DIR} bash ${CMAKE_BINARY_DIR}/regression_scripts/progressive_regression.sh ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/regression_tmp
    DEPENDS imgengine_cli
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)

add_custom_target(regression_geometry
    COMMAND ${CMAKE_COMMAND} -DSOURCE_SCRIPT:FILEPATH=${CMAKE_SOURCE_DIR}/tests/regression/geometry_regression.sh -DNORMALIZED_SCRIPT:FILEPATH=${CMAKE_BINARY_DIR}/regression_scripts/geometry_regression.sh -P ${CMAKE_SOURCE_DIR}/tests/regression/normalize_script.cmake
    COMMAND bash ${CMAKE_BINARY_DIR}/regression_scripts/geometry_regression.sh ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/geometry_regression_tmp
    DEPENDS imgengine_cli
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)

add_custom_target(regression_security
    COMMAND ${CMAKE_COMMAND} -DSOURCE_SCRIPT:FILEPATH=${CMAKE_SOURCE_DIR}/tests/regression/security_regression.sh -DNORMALIZED_SCRIPT:FILEPATH=${CMAKE_BINARY_DIR}/regression_scripts/security_regression.sh -P ${CMAKE_SOURCE_DIR}/tests/regression/normalize_script.cmake
    COMMAND bash ${CMAKE_BINARY_DIR}/regression_scripts/security_regression.sh ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/security_regression_tmp
    DEPENDS imgengine_cli
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)

add_custom_target(regression_output_format
    COMMAND ${CMAKE_COMMAND} -DSOURCE_SCRIPT:FILEPATH=${CMAKE_SOURCE_DIR}/tests/regression/output_format_regression.sh -DNORMALIZED_SCRIPT:FILEPATH=${CMAKE_BINARY_DIR}/regression_scripts/output_format_regression.sh -P ${CMAKE_SOURCE_DIR}/tests/regression/normalize_script.cmake
    COMMAND bash ${CMAKE_BINARY_DIR}/regression_scripts/output_format_regression.sh ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/output_format_regression_tmp
    DEPENDS imgengine_cli
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)

# ── Build summary ──────────────────────────────────────────
message(STATUS "")
message(STATUS "======================================")
message(STATUS " imgengine ${PROJECT_VERSION} build config")
message(STATUS "--------------------------------------")
message(STATUS " Architecture : ${IMGENGINE_ARCH}")
message(STATUS " Sanitizers   : ${IMGENGINE_SANITIZE}")
message(STATUS " LTO          : ${IMGENGINE_LTO}")
message(STATUS " Sandbox      : ${IMGENGINE_SANDBOX}")
message(STATUS " Bench        : ${IMGENGINE_BENCH}")
message(STATUS " Portable     : ${IMGENGINE_PORTABLE_BASELINE}")
message(STATUS "======================================")
message(STATUS "")

# Optional: include clang-format integration (adds `format` and `format-check` targets)
if(EXISTS "${CMAKE_SOURCE_DIR}/cmake/clang-format.cmake")
    include(${CMAKE_SOURCE_DIR}/cmake/clang-format.cmake)
endif()
