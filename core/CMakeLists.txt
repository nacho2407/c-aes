add_library(aes-core STATIC
    src/aes.c
    src/aes_key_schedule.c
)
target_include_directories(aes-core PUBLIC include)
