
add_executable(astroview
  annotation.h annotation.cpp
  coordinates.h coordinates.cpp
  imagemetadata.cpp imagemetadata.h
  imagemetadatatablemodel.h imagemetadatatablemodel.cpp
  main.cpp
  mainwindow.cpp mainwindow.h mainwindow.ui
  palettefactory.h palettefactory.cpp
  project.h project.cpp
  resources.qrc
  settings.h settings.cpp
  structs.cpp structs.h
  bib/bibentry.h bib/bibentry.cpp
  bib/bibio.h bib/bibio.cpp
  bib/bibliography.h bib/bibliography.cpp
  bib/bibliographytablemodel.h bib/bibliographytablemodel.cpp
  analyze/bodycoordinates.h analyze/bodycoordinates.cpp
  dialogs/aboutdialog.cpp dialogs/aboutdialog.h dialogs/aboutdialog.ui
  dialogs/annotationdialog.h dialogs/annotationdialog.cpp dialogs/annotationdialog.ui
  dialogs/annotationeditordialog.h dialogs/annotationeditordialog.cpp dialogs/annotationeditordialog.ui
  dialogs/bibliographydialog.h dialogs/bibliographydialog.cpp dialogs/bibliographydialog.ui
  dialogs/configurationdialog.h dialogs/configurationdialog.cpp dialogs/configurationdialog.ui
  dialogs/fitbodycoordinatesdialog.h dialogs/fitbodycoordinatesdialog.cpp dialogs/fitbodycoordinatesdialog.ui
  dialogs/importbibliographydialog.h dialogs/importbibliographydialog.cpp dialogs/importbibliographydialog.ui
  dialogs/layerconfigurationdialog.h dialogs/layerconfigurationdialog.cpp dialogs/layerconfigurationdialog.ui
  dialogs/newprojectdialog.h dialogs/newprojectdialog.cpp dialogs/newprojectdialog.ui
  dialogs/projectinfodialog.h dialogs/projectinfodialog.cpp dialogs/projectinfodialog.ui
  dialogs/selectlayerdialog.h dialogs/selectlayerdialog.cpp dialogs/selectlayerdialog.ui
  dialogs/textinfodialog.h dialogs/textinfodialog.cpp dialogs/textinfodialog.ui
  io/annotationiohandler.h io/annotationiohandler.cpp
  io/annotationjsonio.h io/annotationjsonio.cpp
  io/fitsio.h io/fitsio.cpp
  io/imageiofactory.cpp io/imageiofactory.h
  io/imageiohandler.cpp io/imageiohandler.h
  io/io.h io/io.cpp
  io/json.hpp io/json_fwd.hpp
  io/qtimageio.h io/qtimageio.cpp
  widgets/annotationframe.h widgets/annotationframe.cpp widgets/annotationframe.ui
  widgets/annotationsframe.h widgets/annotationsframe.cpp widgets/annotationsframe.ui
  widgets/displaycontrolframe.h widgets/displaycontrolframe.cpp widgets/displaycontrolframe.ui
  widgets/displayframe.cpp widgets/displayframe.h widgets/displayframe.ui
  widgets/imagewidget.cpp widgets/imagewidget.h
  widgets/logframe.cpp widgets/logframe.h widgets/logframe.ui
  widgets/projectinfoframe.h widgets/projectinfoframe.cpp widgets/projectinfoframe.ui
  widgets/qtcolorbutton.cpp widgets/qtcolorbutton.h
  widgets/editorframe.h widgets/editorframe.cpp widgets/editorframe.ui
  dialogs/projecteditordialog.h dialogs/projecteditordialog.cpp dialogs/projecteditordialog.ui
  dialogs/imagemetadataentrydialog.h dialogs/imagemetadataentrydialog.cpp dialogs/imagemetadataentrydialog.ui
  analyze/plateconstants.h analyze/plateconstants.cpp
  dialogs/fitplateconstantsdialog.h dialogs/fitplateconstantsdialog.cpp dialogs/fitplateconstantsdialog.ui
  analyze/calibration.h analyze/calibration.cpp
)

target_compile_definitions(astroview PRIVATE ${VIEWER_DEF})

target_include_directories(astroview PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(astroview
  PRIVATE PkgConfig::EIGEN3
  PRIVATE spdlog::spdlog
  PRIVATE pthread
  PRIVATE z
  PRIVATE Qt::Sql
  PRIVATE Qt::Xml
  PRIVATE Qt::Widgets
  PRIVATE Qt::Concurrent
)

if (astrodb-guiqt_FOUND)
  target_link_libraries(astroview
    PRIVATE astrodb::astrodb-guiqt
    PRIVATE astrodb::astrodb-base
  )
endif()

if (CCFITS_FOUND)
  target_link_libraries(astroview
    PRIVATE PkgConfig::CCFITS
    )
endif()

if (CFITSIO_FOUND)
#  target_compile_definitions(capture PRIVATE -DHAVE_CFITSIO)
  target_link_libraries(astroview
    PUBLIC PkgConfig::CFITSIO
    )
endif()

if (EXIV2_FOUND)
  target_link_libraries(astroview
    PRIVATE PkgConfig::EXIV2
  )
endif()


install(TARGETS astroview
  RUNTIME DESTINATION bin
  LIBRARY DESTINATION lib
  ARCHIVE DESTINATION lib
)
