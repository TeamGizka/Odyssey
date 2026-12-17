# Libraries linked into the executable, built from their public sources.

# zlib 1.2.3
set(ZLIB "${CMAKE_CURRENT_SOURCE_DIR}/zlib-1.2.3")
da_c_library(zlib
  ${ZLIB}/adler32.c ${ZLIB}/compress.c ${ZLIB}/crc32.c ${ZLIB}/deflate.c ${ZLIB}/gzio.c ${ZLIB}/infback.c
  ${ZLIB}/inffast.c ${ZLIB}/inflate.c ${ZLIB}/inftrees.c ${ZLIB}/trees.c ${ZLIB}/uncompr.c ${ZLIB}/zutil.c)
target_include_directories(zlib PUBLIC ${ZLIB})

# libjpeg 6b, with the Visual C++ configuration the library ships (jconfig.vc)
set(JPEG "${CMAKE_CURRENT_SOURCE_DIR}/jpeg-6b")
configure_file(${JPEG}/jconfig.vc ${CMAKE_CURRENT_BINARY_DIR}/jpeg/jconfig.h COPYONLY)
da_c_library(jpeg
  ${JPEG}/jcapimin.c ${JPEG}/jcapistd.c ${JPEG}/jccoefct.c ${JPEG}/jccolor.c ${JPEG}/jcdctmgr.c ${JPEG}/jchuff.c
  ${JPEG}/jcinit.c ${JPEG}/jcmainct.c ${JPEG}/jcmarker.c ${JPEG}/jcmaster.c ${JPEG}/jcomapi.c ${JPEG}/jcparam.c
  ${JPEG}/jcphuff.c ${JPEG}/jcprepct.c ${JPEG}/jcsample.c ${JPEG}/jctrans.c ${JPEG}/jdapimin.c ${JPEG}/jdapistd.c
  ${JPEG}/jdatadst.c ${JPEG}/jdatasrc.c ${JPEG}/jdcoefct.c ${JPEG}/jdcolor.c ${JPEG}/jddctmgr.c ${JPEG}/jdhuff.c
  ${JPEG}/jdinput.c ${JPEG}/jdmainct.c ${JPEG}/jdmarker.c ${JPEG}/jdmaster.c ${JPEG}/jdmerge.c ${JPEG}/jdphuff.c
  ${JPEG}/jdpostct.c ${JPEG}/jdsample.c ${JPEG}/jdtrans.c ${JPEG}/jerror.c ${JPEG}/jfdctflt.c ${JPEG}/jfdctfst.c
  ${JPEG}/jfdctint.c ${JPEG}/jidctflt.c ${JPEG}/jidctfst.c ${JPEG}/jidctint.c ${JPEG}/jidctred.c ${JPEG}/jmemmgr.c
  ${JPEG}/jmemnobs.c ${JPEG}/jquant1.c ${JPEG}/jquant2.c ${JPEG}/jutils.c)
target_include_directories(jpeg PUBLIC ${JPEG} ${CMAKE_CURRENT_BINARY_DIR}/jpeg)

# expat 1.95.7, wide-character build
set(EXPAT "${CMAKE_CURRENT_SOURCE_DIR}/expat-1.95.7/lib")
da_c_library(expat ${EXPAT}/xmlparse.c ${EXPAT}/xmlrole.c ${EXPAT}/xmltok.c)
target_compile_definitions(expat PRIVATE WIN32 COMPILED_FROM_DSP XML_UNICODE_WCHAR_T)
target_include_directories(expat PUBLIC ${EXPAT})
