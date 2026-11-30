add_library(collection_media STATIC collection_media.cpp vendor/x360fs.cpp)
target_compile_features(collection_media PUBLIC cxx_std_17)
target_include_directories(collection_media PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
