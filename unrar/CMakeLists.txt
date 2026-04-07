cmake_minimum_required(VERSION 3.16)
project(unrar_wasm CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(UNRAR_SOURCES
  archive.cpp
  arcread.cpp
  blake2s.cpp
  cmddata.cpp
  consio.cpp
  crc.cpp
  crypt.cpp
  dll.cpp
  encname.cpp
  errhnd.cpp
  extinfo.cpp
  extract.cpp
  file.cpp
  filefn.cpp
  filcreat.cpp
  filestr.cpp
  find.cpp
  getbits.cpp
  global.cpp
  hash.cpp
  headers.cpp
  largepage.cpp
  list.cpp
  match.cpp
  options.cpp
  pathfn.cpp
  qopen.cpp
  rar.cpp
  rarvm.cpp
  rawread.cpp
  rdwrfn.cpp
  recvol.cpp
  resource.cpp
  rijndael.cpp
  rs.cpp
  rs16.cpp
  scantree.cpp
  secpassword.cpp
  sha1.cpp
  sha256.cpp
  smallfn.cpp
  strfn.cpp
  strlist.cpp
  system.cpp
  threadpool.cpp
  timefn.cpp
  ui.cpp
  unicode.cpp
  unpack.cpp
  volume.cpp
  wasm/unrar_wasm.cpp
)

add_executable(unrar_wasm ${UNRAR_SOURCES})

target_compile_definitions(unrar_wasm PRIVATE
  _FILE_OFFSET_BITS=64
  _LARGEFILE_SOURCE
  RAR_SMP
  RARDLL
)

target_compile_options(unrar_wasm PRIVATE
  -O3
  -fexceptions
  -Wno-logical-op-parentheses
  -Wno-switch
  -Wno-dangling-else
  -include
  rar.hpp
)

target_include_directories(unrar_wasm PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}/wasm
)

set_target_properties(unrar_wasm PROPERTIES
  OUTPUT_NAME "unrar"
  SUFFIX ".js"
)

target_link_options(unrar_wasm PRIVATE
  -O3
  -fexceptions
  -sALLOW_MEMORY_GROWTH=1
  -sMAXIMUM_MEMORY=2147483648
  -sINITIAL_MEMORY=268435456
  -sMODULARIZE=1
  -sENVIRONMENT=web,worker
  -sEXPORTED_RUNTIME_METHODS=["FS","ccall","cwrap"]
  -sEXPORTED_FUNCTIONS=["_rar_list","_rar_extract_all"]
)

# Ensure global definitions are emitted in global.cpp even with forced includes.
set_source_files_properties(global.cpp PROPERTIES COMPILE_DEFINITIONS INCLUDEGLOBAL)
