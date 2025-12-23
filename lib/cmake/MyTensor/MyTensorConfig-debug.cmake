#----------------------------------------------------------------
# Generated CMake target import file for configuration "Debug".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "MyTensor::myutils" for configuration "Debug"
set_property(TARGET MyTensor::myutils APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(MyTensor::myutils PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_DEBUG "CXX"
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/lib/libmyutils.a"
  )

list(APPEND _cmake_import_check_targets MyTensor::myutils )
list(APPEND _cmake_import_check_files_for_MyTensor::myutils "${_IMPORT_PREFIX}/lib/libmyutils.a" )

# Import target "MyTensor::mytensor" for configuration "Debug"
set_property(TARGET MyTensor::mytensor APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(MyTensor::mytensor PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_DEBUG "CXX"
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/lib/libmytensor.a"
  )

list(APPEND _cmake_import_check_targets MyTensor::mytensor )
list(APPEND _cmake_import_check_files_for_MyTensor::mytensor "${_IMPORT_PREFIX}/lib/libmytensor.a" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
