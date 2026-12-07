cmake_minimum_required(VERSION 3.16)

list(APPEND EXTRA_COMPONENT_DIRS
    "$ENV{IDF_PATH}/examples/bluetooth/nimble/common/nimble_central_utils"
)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(Echoear_base)
