# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "D:/Files/WenqiZhang/TI/DemoCar/tmp/Target_1/default/Project+Target_1")
  file(MAKE_DIRECTORY "D:/Files/WenqiZhang/TI/DemoCar/tmp/Target_1/default/Project+Target_1")
endif()
file(MAKE_DIRECTORY
  "D:/Files/WenqiZhang/TI/DemoCar/tmp/Target_1/default/1"
  "D:/Files/WenqiZhang/TI/DemoCar/tmp/Target_1/default/Project+Target_1"
  "D:/Files/WenqiZhang/TI/DemoCar/tmp/Target_1/default/Project+Target_1/tmp"
  "D:/Files/WenqiZhang/TI/DemoCar/tmp/Target_1/default/Project+Target_1/src/Project+Target_1-stamp"
  "D:/Files/WenqiZhang/TI/DemoCar/tmp/Target_1/default/Project+Target_1/src"
  "D:/Files/WenqiZhang/TI/DemoCar/tmp/Target_1/default/Project+Target_1/src/Project+Target_1-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "D:/Files/WenqiZhang/TI/DemoCar/tmp/Target_1/default/Project+Target_1/src/Project+Target_1-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "D:/Files/WenqiZhang/TI/DemoCar/tmp/Target_1/default/Project+Target_1/src/Project+Target_1-stamp${cfgdir}") # cfgdir has leading slash
endif()
