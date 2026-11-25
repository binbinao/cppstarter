function(add_warnings target)
  target_compile_options(${target} PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
    -Wshadow
  )
  if(CPPSTARTER_WERROR)
    target_compile_options(${target} PRIVATE -Werror)
  endif()
endfunction()
