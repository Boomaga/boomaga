# Files which have to be installed on the host by the user, see README.md.
set(HOST_DIR "${GUI_SHARE_DIR}/host")

foreach(f boomaga-flatpak setup-printer.sh)
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/${f}.in ${CMAKE_CURRENT_BINARY_DIR}/${f} @ONLY)
    install(PROGRAMS ${CMAKE_CURRENT_BINARY_DIR}/${f} DESTINATION ${HOST_DIR})
endforeach()

install(FILES "${CMAKE_BINARY_DIR}/src/backend/cups_backend/boomaga.ppd"
        DESTINATION ${HOST_DIR}
        PERMISSIONS OWNER_READ OWNER_WRITE GROUP_READ WORLD_READ)
