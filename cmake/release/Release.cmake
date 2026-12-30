# JadeEmpire_release: writes release/JadeEmpire.exe from the linked JadeEmpire.exe: what the original recorded about its
# build and no source can produce. First the texts (release_strings.py: the build folder in __FILE__, __DATE__ and
# __TIME__), then the header fields (release_header.py: link time stamps, checksum, PDB record) and the publisher's
# signature (dev/Warriors/res/JadeEmpire.cert, extracted by scripts/extract_res.py).
set(JADE_RELEASE_EXE "${CMAKE_BINARY_DIR}/release/JadeEmpire.exe")
set(JADE_RELEASE_SIGNATURE "${CMAKE_SOURCE_DIR}/dev/Warriors/res/JadeEmpire.cert")
set(JADE_RELEASE_STAGE "${CMAKE_BINARY_DIR}/release/JadeEmpire.strings.exe")
set(JADE_RELEASE_SOURCE_ROOT "c:\\backup\\bioware\\jadepc")  # the compiler writes the folder in lower case
set(JADE_RELEASE_DATE "Jan 23 2007")
set(JADE_RELEASE_TIME "12:55:19")
set(JADE_RELEASE_TIME_DATE_STAMP 0x45B6777A)  # 2007-01-23 21:00:42 UTC
set(JADE_RELEASE_CHECKSUM 0x0037D469)
set(JADE_RELEASE_PDB_GUID c10cc502530f904ca6adc2acef8b022e)
set(JADE_RELEASE_PDB_AGE 1)
set(JADE_RELEASE_PDB "c:\\Backup\\Bioware\\JadePC\\Warriors\\Ship\\JadeEmpire.pdb")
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
  DEPENDS JadeEmpire "${JADE_RELEASE_SIGNATURE}" "${CMAKE_SOURCE_DIR}/cmake/release/release_strings.py"
          "${CMAKE_SOURCE_DIR}/cmake/release/release_header.py"
  COMMENT "Writing release/JadeEmpire.exe"
  VERBATIM)

# The two paths are written over those of this build, in place, so each needs the length of the original one: 24
# characters for dev/, 53 for the PDB, which stands in the folder Ship of a build directory with a name of 6 letters
# (tier-a, tier-b, tier-c). With another length the target stays out of the default build.
string(LENGTH "${CMAKE_SOURCE_DIR}/dev" dev_length)
string(LENGTH "${CMAKE_BINARY_DIR}/Ship/JadeEmpire.pdb" pdb_length)
string(LENGTH "${JADE_RELEASE_SOURCE_ROOT}" dev_wanted)
string(LENGTH "${JADE_RELEASE_PDB}" pdb_wanted)
if(dev_length EQUAL dev_wanted AND pdb_length EQUAL pdb_wanted)
  add_custom_target(JadeEmpire_release ALL DEPENDS "${JADE_RELEASE_EXE}")
else()
  message(NOTICE "release/JadeEmpire.exe will not be written, only Ship/JadeEmpire.exe (README.md, \"The path of dev/\"):\n"
                 "  ${CMAKE_SOURCE_DIR}/dev has ${dev_length} characters, needed are ${dev_wanted}\n"
                 "  ${CMAKE_BINARY_DIR}/Ship/JadeEmpire.pdb has ${pdb_length} characters, needed are ${pdb_wanted}")
  add_custom_target(JadeEmpire_release DEPENDS "${JADE_RELEASE_EXE}")
endif()
