set(target sample)

file(GLOB hdrs "*.h")
file(GLOB srcs "*.cpp")

file(GLOB inc "${INCLUDE}/*.h")

add_executable(${target} ${srcs} ${hdrs} ${inc})

target_link_libraries(${target} ${LIBRARY})