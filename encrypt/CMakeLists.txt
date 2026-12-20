add_executable(aes-encrypt
    aes_encrypt.c
    main.c
)
target_link_libraries(aes-encrypt PRIVATE aes-core)
