cmake_minimum_required(VERSION 3.20)
project(CollectionMediaTests LANGUAGES CXX)

enable_testing()
add_subdirectory(.. media)
add_executable(collection_media_test collection_media_test.cpp)
target_link_libraries(collection_media_test PRIVATE collection_media)
add_test(NAME collection_media COMMAND collection_media_test)
