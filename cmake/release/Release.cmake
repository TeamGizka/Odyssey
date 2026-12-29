# JadeEmpire_release: writes release/JadeEmpire.exe from the linked JadeEmpire.exe: the texts and fields that record where and
# when the original was built. They are environment, not code, and are written after the link: the build folder in __FILE__,
# __DATE__ and __TIME__ (release_strings.py), the link time stamps, the checksum, the PDB record and the publisher's signature
# (release_header.py). The signature comes from your own copy of the shipped executable (scripts/extract_res.py).
#
# Each is written in place, so the build has to run in a folder of the original's length: the path of dev/ has
# 24 characters, for example G:/Odyssey/wt/jade_p/dev, with the build directory of the preset. In another folder the target
# stays out of the default build, and both scripts refuse the image.
set(JADE_RELEASE_SOURCE_ROOT "c:\\backup\\bioware\\jadepc")  # the compiler writes the folder in lower case
set(JADE_RELEASE_DATE "Jan 23 2007")
set(JADE_RELEASE_TIME "12:55:19")
set(JADE_RELEASE_TIME_DATE_STAMP 0x45B6777A)  # 2007-01-23 21:00:42 UTC
set(JADE_RELEASE_CHECKSUM 0x0037D469)
set(JADE_RELEASE_PDB_GUID c10cc502530f904ca6adc2acef8b022e)
set(JADE_RELEASE_PDB_AGE 1)
set(JADE_RELEASE_PDB "c:\\Backup\\Bioware\\JadePC\\Warriors\\Ship\\JadeEmpire.pdb")

if(NOT TARGET JadeEmpire)
  return()
endif()

# With a source folder of the original length the path of this PDB has the length of the original one, 53 characters.
set_target_properties(JadeEmpire PROPERTIES PDB_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/release/pdb")

set(JADE_RELEASE_EXE "${CMAKE_BINARY_DIR}/release/JadeEmpire.exe")
set(JADE_RELEASE_SIGNATURE "${CMAKE_SOURCE_DIR}/dev/Warriors/res/JadeEmpire.cert")
set(JADE_RELEASE_STAGE "${CMAKE_BINARY_DIR}/release/JadeEmpire.strings.exe")
# A file that is not there yet is no dependency: release_header.py then stops and says how to extract it.
set(signature_dependency "")
if(EXISTS "${JADE_RELEASE_SIGNATURE}")
  set(signature_dependency "${JADE_RELEASE_SIGNATURE}")
endif()
add_custom_command(OUTPUT "${JADE_RELEASE_EXE}"
  COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_BINARY_DIR}/release"
  COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_SOURCE_DIR}/cmake/release/release_strings.py"
          --build-root "${CMAKE_SOURCE_DIR}/dev" --root "${JADE_RELEASE_SOURCE_ROOT}"
          --date "${JADE_RELEASE_DATE}" --time "${JADE_RELEASE_TIME}"
          "$<TARGET_FILE:JadeEmpire>" "${JADE_RELEASE_STAGE}"
  COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_SOURCE_DIR}/cmake/release/release_header.py"
          --time-date-stamp ${JADE_RELEASE_TIME_DATE_STAMP} --checksum ${JADE_RELEASE_CHECKSUM}
          --pdb-guid ${JADE_RELEASE_PDB_GUID} --pdb-age ${JADE_RELEASE_PDB_AGE} --pdb-path "${JADE_RELEASE_PDB}"
          --signature "${JADE_RELEASE_SIGNATURE}"
          "${JADE_RELEASE_STAGE}" "${JADE_RELEASE_EXE}"
  COMMAND "${CMAKE_COMMAND}" -E remove "${JADE_RELEASE_STAGE}"
  DEPENDS JadeEmpire ${signature_dependency} "${CMAKE_SOURCE_DIR}/cmake/release/release_strings.py"
          "${CMAKE_SOURCE_DIR}/cmake/release/release_header.py"
  COMMENT "Writing release/JadeEmpire.exe"
  VERBATIM)

string(LENGTH "${CMAKE_SOURCE_DIR}/dev" length)
string(LENGTH "${JADE_RELEASE_SOURCE_ROOT}" wanted)
if(length EQUAL wanted)
  add_custom_target(JadeEmpire_release ALL DEPENDS "${JADE_RELEASE_EXE}")
else()
  message(STATUS "release/JadeEmpire.exe is not written: the path of dev/ has ${length} characters, not ${wanted} (cmake/release/Release.cmake)")
  add_custom_target(JadeEmpire_release DEPENDS "${JADE_RELEASE_EXE}")
endif()
