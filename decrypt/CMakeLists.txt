add_executable(aes-decrypt
    aes_decrypt.c
    main.c
)
target_link_libraries(aes-decrypt PRIVATE aes-core)
