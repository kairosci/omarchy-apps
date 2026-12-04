cmake_minimum_required(VERSION 3.21)
project(omarchy_apps LANGUAGES C CXX)

set(OMARCHY_APP "" CACHE STRING "Build one app from the Omarchy apps monorepo")
set_property(CACHE OMARCHY_APP PROPERTY STRINGS
  fantasi flowtunes folio gliff hype monologue omadoc omadisk omasecrets omacalc omacut omasnap omaview omawrite plain signed ssh-askpass)

set(omarchy_apps
  fantasi
  flowtunes
  folio
  gliff
  hype
  monologue
  omadoc
  omadisk
  omasecrets
  omacalc
  omacut
  omasnap
  omaview
  omawrite
  plain
  signed
  ssh-askpass
)

if(NOT OMARCHY_APP)
  message(FATAL_ERROR "Set OMARCHY_APP to one of: ${omarchy_apps}")
endif()

if(NOT OMARCHY_APP IN_LIST omarchy_apps)
  message(FATAL_ERROR "Unknown OMARCHY_APP '${OMARCHY_APP}'. Choose one of: ${omarchy_apps}")
endif()

add_subdirectory("apps/${OMARCHY_APP}" "${OMARCHY_APP}")
