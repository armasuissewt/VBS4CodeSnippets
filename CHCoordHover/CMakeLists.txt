cmake_minimum_required(VERSION 3.20)
project(CHCoordHover LANGUAGES CXX)
set(DEPS "C:/Program Files/OneArc/GearsStudio/.dependencies" CACHE PATH "Gears headers")
add_library(CHCoordHover SHARED CHCoordHover.cpp)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS InspectFooter.sqf FooterTrial.sqf FooterMenu.sqf FooterField.sqf)
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/InspectFooter.sqf" FOOTER_QUERY)
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/FooterTrial.sqf" FOOTER_TRIAL)
configure_file(FooterProbe.h.in FooterProbe.h @ONLY)
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/FooterMenu.sqf" MENU_SQF)
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/FooterField.sqf" FIELD_SQF)
configure_file(NativeFooter.h.in NativeFooter.h @ONLY)
target_include_directories(CHCoordHover PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
target_compile_features(CHCoordHover PRIVATE cxx_std_17)
foreach(api ComponentAPI/6 CoreAPI/10 PlatformAPI/3 APIHelper/1.1.0 CommonTypesAPI/13
            ApplicationListenerAPI/2 WorldAPI/10 OSServiceAPI/9 OSWindowAPI/5
            OSWindowListenerAPI/5 OSServiceListenerAPI/3 ScreenDrawAPI/1 ObjectAPI/1
            ModelAspectAPI/1 ParticleSourceAspectAPI/3 ParticleAspectAPI/1 TransformationAspectAPI/8 TransformationAspectListenerAPI/5)
    target_include_directories(CHCoordHover PRIVATE "${DEPS}/${api}")
endforeach()

function(gears_header api version)
    set(folder "${api}/${version}")
    if(EXISTS "${DEPS}/${folder}/${api}.h")
        target_include_directories(CHCoordHover PRIVATE "${DEPS}/${folder}")
    else()
        set(archive "${DEPS}/../.cache/Gears/Dependencies/${folder}/${api}-${version}.zip")
        file(ARCHIVE_EXTRACT INPUT "${archive}" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/sdk"
             PATTERNS "${folder}/${api}.h")
        target_include_directories(CHCoordHover PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/sdk/${folder}")
    endif()
endfunction()
gears_header(MissionAPI 9)
gears_header(ScriptAPI 3)
gears_header(MissionEditorAPI 3)
option(VBS4_AUTO_DEPLOY "Deploy CHCoordHover after linking" ON)
set(VBS4_ROOT "C:/Program Files/OneArc/VBS4 26.2 YYMEA_General" CACHE PATH "VBS4 installation")
if(VBS4_AUTO_DEPLOY)
    set(component_dir "${VBS4_ROOT}/MyComponents/CHCoordHover")
    add_custom_command(TARGET CHCoordHover POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${component_dir}"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "$<TARGET_FILE:CHCoordHover>" "${component_dir}/"
        COMMENT "Deploying CHCoordHover to ${component_dir}"
        VERBATIM)
endif()



include(CTest)
if(BUILD_TESTING)
    add_executable(MapLabelTests MapLabelTests.cpp)
    target_compile_features(MapLabelTests PRIVATE cxx_std_17)
    target_include_directories(MapLabelTests PRIVATE "${DEPS}/CoreAPI/10" "${DEPS}/PlatformAPI/3")
    add_test(NAME MapLabel COMMAND MapLabelTests)
endif()
