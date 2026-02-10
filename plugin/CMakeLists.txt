include(KDECompilerSettings NO_POLICY_SCOPE)
include(KDECMakeSettings)

# Compile plugin into shared library
set(mpdplugin_SRCS
    mpditem.cpp
    mpdplugin.cpp
    mpdcontroller.cpp
    albumartitem.cpp
)

add_library(mpdplugin SHARED ${mpdplugin_SRCS})
target_link_libraries( mpdplugin
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    mpdclient 
)

install(TARGETS mpdplugin LIBRARY DESTINATION ${KDE_INSTALL_QMLDIR}/com/github/jiriki/mpdclient)
install(FILES qmldir DESTINATION ${KDE_INSTALL_QMLDIR}/com/github/jiriki/mpdclient)
