# Creates an AppStream metainfo file from a template, and adds the translations
# from the PO files in _PO_DIR. Without msgfmt the file is left untranslated.
function(CREATE_METAINFO_FILE _IN_FILE _OUT_FILE _PO_DIR)
    configure_file(${_IN_FILE} ${_OUT_FILE} @ONLY)

    file(GLOB po_files CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/${_PO_DIR}/*.po)
    if (NOT po_files)
        return()
    endif()

    find_program(MSGFMT_EXECUTABLE msgfmt)
    if (NOT MSGFMT_EXECUTABLE)
        message(WARNING "msgfmt was not found, the metainfo file will not be translated")
        return()
    endif()

    # msgfmt needs a LINGUAS file. It is generated, so that a new PO file is
    # all it takes to add a language.
    set(work_dir ${CMAKE_CURRENT_BINARY_DIR}/metainfo)
    file(REMOVE_RECURSE ${work_dir})
    set(linguas "")
    foreach(po_file ${po_files})
        get_filename_component(lang ${po_file} NAME_WE)
        # msgfmt only knows the gettext spelling of the Latin script modifier,
        # Weblate uses "uz_Latn".
        string(REGEX REPLACE "[_@]Latn$" "@latin" lang "${lang}")
        configure_file(${po_file} ${work_dir}/${lang}.po COPYONLY)
        string(APPEND linguas "${lang}\n")
    endforeach()
    file(WRITE ${work_dir}/LINGUAS "${linguas}")

    get_filename_component(out_name ${_OUT_FILE} NAME)
    execute_process(
        COMMAND ${MSGFMT_EXECUTABLE} --xml --template=${_OUT_FILE} -d ${work_dir} -o ${work_dir}/${out_name}
        RESULT_VARIABLE result
        ERROR_VARIABLE  error
    )
    if (NOT result EQUAL 0)
        message(WARNING "Unable to translate the metainfo file: ${error}")
        return()
    endif()

    # msgfmt copies a bare "&" from a translation as is, which is invalid XML.
    file(READ ${work_dir}/${out_name} contents)
    string(ASCII 1 mark)
    string(REGEX REPLACE "&(amp|lt|gt|quot|apos|#[0-9]+|#x[0-9a-fA-F]+);" "${mark}\\1;" contents "${contents}")
    string(REPLACE "&" "&amp;" contents "${contents}")
    string(REPLACE "${mark}" "&" contents "${contents}")
    file(WRITE ${_OUT_FILE} "${contents}")
endfunction()
