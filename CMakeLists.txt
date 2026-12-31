cmake_minimum_required(VERSION 3.28)

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
endif()

if (POLICY CMP0174)
  cmake_policy(SET CMP0174 NEW)
endif()

if(APPLE)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0")
endif()

file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" APP_VERSION)
string(STRIP "${APP_VERSION}" APP_VERSION)

project("impacto" VERSION ${APP_VERSION})
SET(APP_VERSION_SHORT)

include(FetchContent)
find_package(PkgConfig)

set(CMAKE_INSTALL_SYSTEM_RUNTIME_DESTINATION ".")
include(InstallRequiredSystemLibraries)

if (EMSCRIPTEN)
    list(APPEND CMAKE_MODULE_PATH ${EMSCRIPTEN_ROOT_PATH}/cmake/Modules)
endif ()

set(Impacto_Src
    src/main.cpp
    src/log.cpp
    src/util.cpp
    src/workqueue.cpp
    src/game.cpp
    src/mem.cpp
    src/modelviewer.cpp
    src/characterviewer.cpp
    src/spritesheet.cpp
    src/spriteanimation.cpp
    src/sequencedanimation.cpp
    src/background2d.cpp
    src/mask2d.cpp
    src/character2d.cpp
    src/inputsystem.cpp
    src/voicetable.cpp
    src/animation.cpp

    src/text/backlogpage.cpp
    src/text/text.cpp
    src/text/textpage.cpp
    src/text/textparser.cpp
    src/text/tipspage.cpp
    src/text/typewritereffect.cpp
    src/text/dialoguepage.cpp

    src/text/fonts/edgedetectedsinglevariablewidthsheetfont.cpp
    src/text/fonts/externalfont.cpp
    src/text/fonts/font.cpp

    src/effects/wave.cpp
    src/effects/blur.cpp
    src/effects/mosaic.cpp
    src/effects/chlcc/butterflyeffect.cpp
    src/effects/chlcc/bubbleseffect.cpp
    src/effects/chlcc/eyecatch.cpp

    src/renderer/renderer.cpp
    src/renderer/window.cpp

    src/data/savesystem.cpp
    src/data/tipssystem.cpp
    src/data/achievementsystem.cpp
    src/data/achievementsystemcommon.cpp

    src/profile/profile.cpp
    src/profile/profile_internal.cpp
    src/profile/basepaths.cpp
    src/profile/gamedefinitions.cpp
    src/userconfig.cpp
    src/profile/game.cpp
    src/profile/patch.cpp
    src/profile/vfs.cpp
    src/profile/scene3d.cpp
    src/profile/sprites.cpp
    src/profile/animations.cpp
    src/profile/charset.cpp
    src/profile/fonts.cpp
    src/profile/dialogue.cpp
    src/profile/vm.cpp
    src/profile/scriptvars.cpp
    src/profile/scriptinput.cpp
    src/profile/configsystem.cpp
    src/profile/subtitle.cpp
    src/profile/discord.cpp

    src/profile/data/bgeff.cpp
    src/profile/data/savesystem.cpp
    src/profile/data/tipssystem.cpp
    src/profile/data/achievementsystem.cpp
    src/profile/data/waveeffects.cpp

    src/profile/hud/saveicon.cpp
    src/profile/hud/loadingdisplay.cpp
    src/profile/hud/datedisplay.cpp
    src/profile/hud/tipsnotification.cpp

    src/profile/ui/commonmenu.cpp
    src/profile/ui/systemmenu.cpp
    src/profile/ui/titlemenu.cpp
    src/profile/ui/savemenu.cpp
    src/profile/ui/sysmesbox.cpp
    src/profile/ui/selectionmenu.cpp
    src/profile/ui/backlogmenu.cpp
    src/profile/ui/optionsmenu.cpp
    src/profile/ui/tipsmenu.cpp
    src/profile/ui/extramenus.cpp
    src/profile/ui/trophymenu.cpp
    src/profile/ui/helpmenu.cpp
    src/profile/overlay/helpmenu.cpp
    src/profile/ui/gamespecific.cpp
    src/profile/ui/buttonprompticons.cpp

    src/profile/games/rne/tilebackground.cpp
    src/profile/games/rne/systemmenu.cpp
    src/profile/games/rne/titlemenu.cpp
    src/profile/games/rne/sysmesbox.cpp

    src/profile/games/dash/titlemenu.cpp

    src/profile/games/chlcc/commonmenu.cpp
    src/profile/games/chlcc/dialoguebox.cpp
    src/profile/games/chlcc/titlemenu.cpp
    src/profile/games/chlcc/savemenu.cpp
    src/profile/games/chlcc/sysmesbox.cpp
    src/profile/games/chlcc/clearlistmenu.cpp
    src/profile/games/chlcc/moviemenu.cpp
    src/profile/games/chlcc/albummenu.cpp
    src/profile/games/chlcc/musicmenu.cpp
    src/profile/games/chlcc/tipsmenu.cpp
    src/profile/games/chlcc/optionsmenu.cpp
    src/profile/games/chlcc/backlogmenu.cpp
    src/profile/games/chlcc/systemmenu.cpp
    src/profile/games/chlcc/trophymenu.cpp
    src/profile/games/chlcc/delusiontrigger.cpp
    src/profile/games/chlcc/tipsnotification.cpp

    src/profile/games/cc/backlogmenu.cpp
    src/profile/games/cc/dialoguebox.cpp
    src/profile/games/cc/titlemenu.cpp
    src/profile/games/cc/sysmesbox.cpp

    src/profile/games/cclcc/systemmenu.cpp
    src/profile/games/cclcc/titlemenu.cpp
    src/profile/games/cclcc/savemenu.cpp
    src/profile/games/cclcc/optionsmenu.cpp
    src/profile/games/cclcc/tipsmenu.cpp
    src/profile/games/cclcc/clearlistmenu.cpp
    src/profile/games/cclcc/librarymenu.cpp
    src/profile/games/cclcc/tipsnotification.cpp
    src/profile/games/cclcc/mapsystem.cpp
    src/profile/games/cclcc/delusiontrigger.cpp
    src/profile/games/cclcc/yesnotrigger.cpp
    src/profile/games/cclcc/helpmenu.cpp

    src/profile/games/mo6tw/backlogmenu.cpp
    src/profile/games/mo6tw/dialoguebox.cpp
    src/profile/games/mo6tw/sysmesbox.cpp
    src/profile/games/mo6tw/systemmenu.cpp
    src/profile/games/mo6tw/titlemenu.cpp
    src/profile/games/mo6tw/savemenu.cpp
    src/profile/games/mo6tw/optionsmenu.cpp
    src/profile/games/mo6tw/tipsmenu.cpp
    src/profile/games/mo6tw/clearlistmenu.cpp
    src/profile/games/mo6tw/moviemenu.cpp
    src/profile/games/mo6tw/actorsvoicemenu.cpp
    src/profile/games/mo6tw/musicmenu.cpp
    src/profile/games/mo6tw/albummenu.cpp
    src/profile/games/mo6tw/tipsnotification.cpp

    src/profile/games/mo8/titlemenu.cpp
    src/profile/games/mo8/systemmenu.cpp
    src/profile/games/mo8/optionsmenu.cpp
    src/profile/games/mo8/savemenu.cpp

    src/profile/games/darling/sysmesbox.cpp

    src/games/rne/tilebackground.cpp
    src/games/rne/systemmenu.cpp
    src/games/rne/titlemenu.cpp
    src/games/rne/sysmesbox.cpp

    src/games/dash/titlemenu.cpp

    src/games/chlcc/achievementsystem.cpp
    src/games/chlcc/commonmenu.cpp
    src/games/chlcc/titlemenu.cpp
    src/games/chlcc/savemenu.cpp
    src/games/chlcc/sysmesbox.cpp
    src/games/chlcc/animations/selectprompt.cpp
    src/games/chlcc/animations/menutransition.cpp
    src/games/chlcc/animations/saveicon.cpp
    src/games/chlcc/savesystem.cpp
    src/games/chlcc/tipssystem.cpp
    src/games/chlcc/clearlistmenu.cpp
    src/games/chlcc/moviemenu.cpp
    src/games/chlcc/albummenu.cpp
    src/games/chlcc/musicmenu.cpp
    src/games/chlcc/tipsmenu.cpp
    src/games/chlcc/optionsmenu.cpp
    src/games/chlcc/backlogmenu.cpp
    src/games/chlcc/systemmenu.cpp
    src/games/chlcc/trophymenu.cpp
    src/games/chlcc/delusiontrigger.cpp
    src/games/chlcc/introsequence.cpp

    src/games/cc/backlogmenu.cpp
    src/games/cc/titlemenu.cpp
    src/games/cc/sysmesbox.cpp

    src/games/cclcc/achievementsystem.cpp
    src/games/cclcc/commonmenu.cpp
    src/games/cclcc/titlemenu.cpp
    src/games/cclcc/savemenu.cpp
    src/games/cclcc/optionsmenu.cpp
    src/games/cclcc/tipsmenu.cpp
    src/games/cclcc/tipssystem.cpp
    src/games/cclcc/clearlistmenu.cpp
    src/games/cclcc/librarymenu.cpp
    src/games/cclcc/librarysubmenus.cpp
    src/games/cclcc/albummenu.cpp
    src/games/cclcc/musicmenu.cpp
    src/games/cclcc/moviemenu.cpp
    src/games/cclcc/mapsystem.cpp
    src/games/cclcc/delusiontrigger.cpp
    src/games/cclcc/yesnotrigger.cpp
    src/games/cclcc/savesystem.cpp
    src/games/cclcc/savesystem_ps4.cpp
    src/games/cclcc/savesystem_switch.cpp
    src/games/cclcc/systemmenu.cpp
    src/games/cclcc/helpmenu.cpp

    src/games/mo6tw/backlogmenu.cpp
    src/games/mo6tw/sysmesbox.cpp
    src/games/mo6tw/systemmenu.cpp
    src/games/mo6tw/titlemenu.cpp
    src/games/mo6tw/savemenu.cpp
    src/games/mo6tw/optionsmenu.cpp
    src/games/mo6tw/tipsmenu.cpp
    src/games/mo6tw/savesystem.cpp
    src/games/mo6tw/tipssystem.cpp
    src/games/mo6tw/clearlistmenu.cpp
    src/games/mo6tw/moviemenu.cpp
    src/games/mo6tw/actorsvoicemenu.cpp
    src/games/mo6tw/musicmenu.cpp
    src/games/mo6tw/albummenu.cpp

    src/games/mo8/titlemenu.cpp
    src/games/mo8/systemmenu.cpp
    src/games/mo8/optionsmenu.cpp
    src/games/mo8/savemenu.cpp

    src/games/darling/sysmesbox.cpp

    src/hud/dialoguebox.cpp
    src/hud/defaultsaveiconanimation.cpp
    src/hud/datedisplay.cpp
    src/hud/saveicondisplay.cpp
    src/hud/loadingdisplay.cpp
    src/hud/nametagdisplay.cpp
    src/hud/autoicondisplay.cpp
    src/hud/skipicondisplay.cpp
    src/hud/waiticondisplay.cpp
    src/hud/tipsnotification.cpp

    src/hud/cc/dialoguebox.cpp
    src/hud/cc/nametagdisplay.cpp

    src/hud/cclcc/tipsnotification.cpp

    src/hud/chlcc/dialoguebox.cpp
    src/hud/chlcc/nametagdisplay.cpp
    src/hud/chlcc/tipsnotification.cpp

    src/hud/mo6tw/dialoguebox.cpp
    src/hud/mo6tw/tipsnotification.cpp

    src/hud/rne/datedisplay.cpp

    src/ui/widget.cpp
    src/ui/menu.cpp
    src/ui/nullmenu.cpp
    src/ui/selectionmenu.cpp
    src/ui/sysmesbox.cpp
    src/ui/backlogmenu.cpp
    src/ui/tipsmenu.cpp
    src/ui/optionsmenu.cpp
    src/ui/widgets/label.cpp
    src/ui/widgets/button.cpp
    src/ui/widgets/backlogentry.cpp
    src/ui/widgets/scrollbar.cpp
    src/ui/widgets/toggle.cpp
    src/ui/widgets/optiongroup.cpp
    src/ui/widgets/group.cpp
    src/ui/widgets/carousel.cpp
    src/ui/widgets/cgviewer.cpp
    src/ui/widgets/clickarea.cpp
    src/ui/widgets/mo6tw/titlebutton.cpp
    src/ui/widgets/mo6tw/saveentrybutton.cpp
    src/ui/widgets/mo6tw/tipsentrybutton.cpp
    src/ui/widgets/mo6tw/scenelistentry.cpp
    src/ui/widgets/mo6tw/imagethumbnailbutton.cpp
    src/ui/widgets/mo6tw/albumthumbnailbutton.cpp
    src/ui/widgets/mo6tw/actorsvoicebutton.cpp
    src/ui/widgets/mo6tw/albumcharacterbutton.cpp
    src/ui/widgets/chlcc/titlebutton.cpp
    src/ui/widgets/chlcc/saveentrybutton.cpp
    src/ui/widgets/chlcc/systemmenuentrybutton.cpp
    src/ui/widgets/chlcc/systemmessagebutton.cpp
    src/ui/widgets/chlcc/moviemenuentrybutton.cpp
    src/ui/widgets/chlcc/albumthumbnailbutton.cpp
    src/ui/widgets/chlcc/trackselectbutton.cpp
    src/ui/widgets/chlcc/backlogentry.cpp
    src/ui/widgets/chlcc/trophymenuentry.cpp
    src/ui/widgets/chlcc/optionsentry.cpp
    src/ui/widgets/chlcc/optionsbutton.cpp
    src/ui/widgets/chlcc/optionsslider.cpp
    src/ui/widgets/chlcc/tipsentrybutton.cpp
    src/ui/widgets/rne/sysmenubutton.cpp
    src/ui/widgets/cc/backlogentry.cpp
    src/ui/widgets/cc/titlebutton.cpp
    src/ui/widgets/cclcc/titlebutton.cpp
    src/ui/widgets/cclcc/optionsentry.cpp
    src/ui/widgets/cclcc/optionsbinarybutton.cpp
    src/ui/widgets/cclcc/optionsslider.cpp
    src/ui/widgets/cclcc/optionsvoiceslider.cpp
    src/ui/widgets/cclcc/saveentrybutton.cpp
    src/ui/widgets/cclcc/sysmenubutton.cpp
    src/ui/widgets/cclcc/tipsentrybutton.cpp
    src/ui/widgets/cclcc/tipstabgroup.cpp
    src/ui/gamespecific.cpp
    src/ui/buttonprompt.cpp

    src/stbi_impl.c

    src/renderer/3d/camera.cpp
    src/renderer/3d/model.cpp
    src/renderer/3d/transform.cpp
    src/renderer/3d/animation.cpp
    src/renderer/3d/modelanimator.cpp

    src/io/filemeta.cpp
    src/io/vfs.cpp
    src/io/assetpath.cpp
    src/io/memorystream.cpp
    src/io/physicalfilestream.cpp
    src/io/uncompressedstream.cpp
    src/io/zlibstream.cpp
    src/io/vfsarchive.cpp
    src/io/mpkarchive.cpp
    src/io/cpkarchive.cpp
    src/io/lnk4archive.cpp
    src/io/textarchive.cpp
    src/io/afsarchive.cpp
    src/io/fsfolderarchive.cpp

    src/texture/texture.cpp
    src/texture/s3tc.cpp
    src/texture/bcdecode.cpp
    src/texture/bntxloader.cpp
    src/texture/gxtloader.cpp
    src/texture/plainloader.cpp
    src/texture/stbiloader.cpp
    src/texture/ddsloader.cpp
    src/texture/webpdecode.cpp

    src/vm/vm.cpp
    src/vm/expression.cpp
    src/vm/thread.cpp
    src/vm/inst_system.cpp
    src/vm/inst_controlflow.cpp
    src/vm/inst_dialogue.cpp
    src/vm/inst_gamespecific.cpp
    src/vm/inst_graphics2d.cpp
    src/vm/inst_graphics3d.cpp
    src/vm/inst_misc.cpp
    src/vm/inst_movie.cpp
    src/vm/inst_sound.cpp

    src/vm/interface/scene3d.cpp
    src/vm/interface/input.cpp

    src/audio/audiosystem.cpp
    src/audio/audiochannel.cpp
    src/audio/audiostream.cpp
    src/audio/vorbisaudiostream.cpp
    src/audio/atrac9audiostream.cpp
    src/audio/adxaudiostream.cpp
    src/audio/hcaaudiostream.cpp
    src/audio/lopusaudiostream.cpp

    src/video/videosystem.cpp
    src/video/videoplayer.cpp
    src/video/clock.cpp

    src/subtitle/subtitlesystem.cpp

    src/tester/tester.cpp
)

set(Impacto_Header
    src/impacto.h
    src/log.h
    src/util.h
    src/workqueue.h
    src/game.h
    src/mem.h
    src/modelviewer.h
    src/characterviewer.h
    src/spritesheet.h
    src/spriteanimation.h
    src/sequencedanimation.h
    src/background2d.h
    src/mask2d.h
    src/character2d.h
    src/loadable.h
    src/inputsystem.h
    src/rng.h
    src/animation.h

    src/text/backlogpage.h
    src/text/text.h
    src/text/textpage.h
    src/text/textparser.h
    src/text/tipspage.h
    src/text/typewritereffect.h
    src/text/dialoguepage.h
    src/text/processedtextglyph.h

    src/text/fonts/font.h

    src/effects/wave.h
    src/effects/blur.h
    src/effects/mosaic.h
    src/effects/chlcc/butterflyeffect.h
    src/effects/chlcc/bubbleseffect.h
    src/effects/chlcc/eyecatch.h

    src/renderer/renderer.h
    src/renderer/window.h
    src/renderer/yuvframe.h
    src/renderer/nv12frame.h

    src/data/savesystem.h
    src/data/tipssystem.h
    src/data/achievementsystem.h
    src/data/achievementsystemcommon.h

    src/profile/profile.h
    src/profile/profile_internal.h
    src/profile/basepaths.h
    src/profile/gamedefinitions.h
    src/userconfig.h
    src/profile/game.h
    src/profile/patch.h
    src/profile/vfs.h
    src/profile/scene3d.h
    src/profile/sprites.h
    src/profile/animations.h
    src/profile/charset.h
    src/profile/fonts.h
    src/profile/dialogue.h
    src/profile/vm.h
    src/profile/scriptvars.h
    src/profile/scriptinput.h
    src/profile/configsystem.h
    src/profile/subtitle.h
    src/profile/discord.h

    src/profile/data/bgeff.h
    src/profile/data/savesystem.h
    src/profile/data/tipssystem.h
    src/profile/data/achievementsystem.h
    src/profile/data/waveeffects.h

    src/profile/hud/saveicon.h
    src/profile/hud/loadingdisplay.h
    src/profile/hud/datedisplay.h
    src/profile/hud/tipsnotification.h

    src/profile/ui/commonmenu.h
    src/profile/ui/systemmenu.h
    src/profile/ui/titlemenu.h
    src/profile/ui/savemenu.h
    src/profile/ui/sysmesbox.h
    src/profile/ui/selectionmenu.h
    src/profile/ui/backlogmenu.h
    src/profile/ui/optionsmenu.h
    src/profile/ui/tipsmenu.h
    src/profile/ui/extramenus.h
    src/profile/ui/trophymenu.h
    src/profile/ui/helpmenu.h
    src/profile/overlay/helpmenu.h
    src/profile/ui/gamespecific.h
    src/profile/ui/buttonprompticons.h

    src/profile/games/rne/tilebackground.h
    src/profile/games/rne/systemmenu.h
    src/profile/games/rne/titlemenu.h
    src/profile/games/rne/sysmesbox.h

    src/profile/games/dash/titlemenu.h

    src/profile/games/chlcc/commonmenu.h
    src/profile/games/chlcc/dialoguebox.h
    src/profile/games/chlcc/titlemenu.h
    src/profile/games/chlcc/savemenu.h
    src/profile/games/chlcc/sysmesbox.h
    src/profile/games/chlcc/clearlistmenu.h
    src/profile/games/chlcc/moviemenu.h
    src/profile/games/chlcc/albummenu.h
    src/profile/games/chlcc/musicmenu.h
    src/profile/games/chlcc/tipsmenu.h
    src/profile/games/chlcc/optionsmenu.h
    src/profile/games/chlcc/backlogmenu.h
    src/profile/games/chlcc/systemmenu.h
    src/profile/games/chlcc/trophymenu.h
    src/profile/games/chlcc/delusiontrigger.h
    src/profile/games/chlcc/tipsnotification.h

    src/profile/games/cc/backlogmenu.h
    src/profile/games/cc/dialoguebox.h
    src/profile/games/cc/titlemenu.h
    src/profile/games/cc/sysmesbox.h

    src/profile/games/cclcc/titlemenu.h
    src/profile/games/cclcc/savemenu.h
    src/profile/games/cclcc/optionsmenu.h
    src/profile/games/cclcc/tipsmenu.h
    src/profile/games/cclcc/clearlistmenu.h
    src/profile/games/cclcc/librarymenu.h
    src/profile/games/cclcc/tipsnotification.h
    src/profile/games/cclcc/mapsystem.h
    src/profile/games/cclcc/delusiontrigger.h
    src/profile/games/cclcc/helpmenu.h

    src/profile/games/mo6tw/backlogmenu.h
    src/profile/games/mo6tw/dialoguebox.h
    src/profile/games/mo6tw/sysmesbox.h
    src/profile/games/mo6tw/systemmenu.h
    src/profile/games/mo6tw/titlemenu.h
    src/profile/games/mo6tw/savemenu.h
    src/profile/games/mo6tw/optionsmenu.h
    src/profile/games/mo6tw/tipsmenu.h
    src/profile/games/mo6tw/clearlistmenu.h
    src/profile/games/mo6tw/moviemenu.h
    src/profile/games/mo6tw/actorsvoicemenu.h
    src/profile/games/mo6tw/musicmenu.h
    src/profile/games/mo6tw/albummenu.h
    src/profile/games/mo6tw/tipsnotification.h

    src/profile/games/mo8/titlemenu.h
    src/profile/games/mo8/systemmenu.h
    src/profile/games/mo8/optionsmenu.h
    src/profile/games/mo8/savemenu.h

    src/profile/games/darling/sysmesbox.h

    src/games/rne/tilebackground.h
    src/games/rne/systemmenu.h
    src/games/rne/titlemenu.h
    src/games/rne/sysmesbox.h

    src/games/dash/titlemenu.h

    src/games/chlcc/achievementsystem.h
    src/games/chlcc/commonmenu.h
    src/games/chlcc/titlemenu.h
    src/games/chlcc/savemenu.h
    src/games/chlcc/sysmesbox.h
    src/games/chlcc/animations/selectprompt.h
    src/games/chlcc/animations/menutransition.h
    src/games/chlcc/animations/saveicon.h
    src/games/chlcc/savesystem.h
    src/games/chlcc/tipssystem.h
    src/games/chlcc/clearlistmenu.h
    src/games/chlcc/moviemenu.h
    src/games/chlcc/albummenu.h
    src/games/chlcc/musicmenu.h
    src/games/chlcc/tipsmenu.h
    src/games/chlcc/optionsmenu.h
    src/games/chlcc/backlogmenu.h
    src/games/chlcc/systemmenu.h
    src/games/chlcc/trophymenu.h
    src/games/chlcc/delusiontrigger.h
    src/games/chlcc/introsequence.h

    src/games/cc/titlemenu.h
    src/games/cc/sysmesbox.h

    src/games/cclcc/achievementsystem.h
    src/games/cclcc/commonmenu.h
    src/games/cclcc/titlemenu.h
    src/games/cclcc/savemenu.h
    src/games/cclcc/optionsmenu.h
    src/games/cclcc/tipsmenu.h
    src/games/cclcc/clearlistmenu.h
    src/games/cclcc/librarymenu.h
    src/games/cclcc/librarysubmenus.h
    src/games/cclcc/albummenu.h
    src/games/cclcc/musicmenu.h
    src/games/cclcc/moviemenu.h
    src/games/cclcc/mapsystem.h
    src/games/cclcc/delusiontrigger.h
    src/games/cclcc/helpmenu.h

    src/games/mo6tw/sysmesbox.h
    src/games/mo6tw/systemmenu.h
    src/games/mo6tw/titlemenu.h
    src/games/mo6tw/savemenu.h
    src/games/mo6tw/optionsmenu.h
    src/games/mo6tw/tipsmenu.h
    src/games/mo6tw/savesystem.h
    src/games/mo6tw/tipssystem.h
    src/games/mo6tw/clearlistmenu.h
    src/games/mo6tw/moviemenu.h
    src/games/mo6tw/actorsvoicemenu.h
    src/games/mo6tw/musicmenu.h
    src/games/mo6tw/albummenu.h

    src/games/mo8/titlemenu.h
    src/games/mo8/systemmenu.h
    src/games/mo8/optionsmenu.h
    src/games/mo8/savemenu.h

    src/games/darling/sysmesbox.h

    src/hud/dialoguebox.h
    src/hud/defaultsaveiconanimation.h
    src/hud/datedisplay.h
    src/hud/saveicondisplay.h
    src/hud/loadingdisplay.h
    src/hud/nametagdisplay.h
    src/hud/autoicondisplay.h
    src/hud/skipicondisplay.h
    src/hud/waiticondisplay.h
    src/hud/tipsnotification.h

    src/hud/cc/dialoguebox.h
    src/hud/cc/nametagdisplay.h

    src/hud/cclcc/tipsnotification.h

    src/hud/chlcc/dialoguebox.h
    src/hud/chlcc/nametagdisplay.h
    src/hud/chlcc/tipsnotification.h

    src/hud/mo6tw/dialoguebox.h
    src/hud/mo6tw/tipsnotification.h

    src/hud/rne/datedisplay.h

    src/ui/ui.h
    src/ui/menu.h
    src/ui/nullmenu.h
    src/ui/selectionmenu.h
    src/ui/sysmesbox.h
    src/ui/backlogmenu.h
    src/ui/tipsmenu.h
    src/ui/optionsmenu.h
    src/ui/widget.h
    src/ui/widgets/label.h
    src/ui/widgets/button.h
    src/ui/widgets/backlogentry.h
    src/ui/widgets/scrollbar.h
    src/ui/widgets/toggle.h
    src/ui/widgets/optiongroup.h
    src/ui/widgets/group.h
    src/ui/widgets/carousel.h
    src/ui/widgets/cgviewer.h
    src/ui/widgets/clickarea.h
    src/ui/widgets/mo6tw/titlebutton.h
    src/ui/widgets/mo6tw/saveentrybutton.h
    src/ui/widgets/mo6tw/tipsentrybutton.h
    src/ui/widgets/mo6tw/scenelistentry.h
    src/ui/widgets/mo6tw/imagethumbnailbutton.h
    src/ui/widgets/mo6tw/albumthumbnailbutton.h
    src/ui/widgets/mo6tw/actorsvoicebutton.h
    src/ui/widgets/mo6tw/albumcharacterbutton.h
    src/ui/widgets/chlcc/titlebutton.h
    src/ui/widgets/chlcc/saveentrybutton.h
    src/ui/widgets/chlcc/tipsentrybutton.h
    src/ui/widgets/chlcc/systemmenuentrybutton.h
    src/ui/widgets/chlcc/systemmessagebutton.h
    src/ui/widgets/chlcc/moviemenuentrybutton.h
    src/ui/widgets/chlcc/albumthumbnailbutton.h
    src/ui/widgets/chlcc/trackselectbutton.h
    src/ui/widgets/chlcc/backlogentry.h
    src/ui/widgets/chlcc/trophymenuentry.h
    src/ui/widgets/chlcc/optionsentry.h
    src/ui/widgets/chlcc/optionsbutton.h
    src/ui/widgets/chlcc/optionsslider.h
    src/ui/widgets/rne/sysmenubutton.h
    src/ui/widgets/cc/backlogentry.h
    src/ui/widgets/cc/titlebutton.h
    src/ui/widgets/cclcc/titlebutton.h
    src/ui/widgets/cclcc/optionsentry.h
    src/ui/widgets/cclcc/optionsbinarybutton.h
    src/ui/widgets/cclcc/optionsslider.h
    src/ui/widgets/cclcc/optionsvoiceslider.h
    src/ui/gamespecific.h
    src/ui/buttonprompt.h

    src/renderer/3d/camera.h
    src/renderer/3d/model.h
    src/renderer/3d/renderable3d.h
    src/renderer/3d/transform.h
    src/renderer/3d/scene.h
    src/renderer/3d/animation.h
    src/renderer/3d/modelanimator.h

    src/io/io.h
    src/io/vfs.h
    src/io/buffering.h
    src/io/filemeta.h
    src/io/assetpath.h
    src/io/stream.h
    src/io/dummystream.h
    src/io/memorystream.h
    src/io/physicalfilestream.h
    src/io/uncompressedstream.h
    src/io/zlibstream.h
    src/io/vfsarchive.h
    src/io/mpkarchive.h
    src/io/cpkarchive.h
    src/io/lnk4archive.h
    src/io/textarchive.h
    src/io/afsarchive.h
    src/io/fsfolderarchive.h

    src/texture/texture.h
    src/texture/s3tc.h
    src/texture/bcdecode.h
    src/texture/gxtloader.h
    src/texture/bntxloader.h
    src/texture/plainloader.h

    src/integration/discordrichpresence.h

    src/vm/vm.h
    src/vm/expression.h
    src/vm/thread.h
    src/vm/inst_macros.inc
    src/vm/inst_system.h
    src/vm/inst_controlflow.h
    src/vm/inst_dialogue.h
    src/vm/inst_gamespecific.h
    src/vm/inst_graphics2d.h
    src/vm/inst_graphics3d.h
    src/vm/inst_misc.h
    src/vm/inst_movie.h
    src/vm/inst_sound.h
    src/vm/opcodetables_cc.h
    src/vm/opcodetables_chlcc.h
    src/vm/opcodetables_chn.h
    src/vm/opcodetables_darling.h
    src/vm/opcodetables_dash.h
    src/vm/opcodetables_lccswitch.h
    src/vm/opcodetables_mo6tw.h
    src/vm/opcodetables_mo7.h
    src/vm/opcodetables_mo8.h
    src/vm/opcodetables_rne.h
    src/vm/opcodetables_sgps3.h

    src/vm/interface/scene3d.h
    src/vm/interface/input.h

    src/audio/audiobackend.h
    src/audio/audiosystem.h
    src/audio/audiocommon.h
    src/audio/audiochannel.h
    src/audio/audiostream.h
    src/audio/buffering.h
    src/audio/ffmpegaudioplayer.h
    src/audio/vorbisaudiostream.h
    src/audio/atrac9audiostream.h
    src/audio/adxaudiostream.h
    src/audio/hcaaudiostream.h
    src/audio/lopusaudiostream.h

    src/video/videosystem.h
    src/video/videoplayer.h
    src/video/clock.h

    src/subtitle/subtitlesystem.h
    src/subtitle/subtitlerenderer.h

    src/tester/tester.h
)

if (WIN32)
    list(APPEND Impacto_Src
        windows/manifest_windows.manifest
        windows/app.rc
    )
endif ()

add_library(clHCA STATIC vendor/clHCA/clHCA.c)
target_include_directories(clHCA PUBLIC vendor/clHCA)

add_library(minilua STATIC vendor/minilua/minilua_impl.c)
target_include_directories(minilua PUBLIC vendor)

add_library(pcg STATIC vendor/pcg/src/pcg_basic.c)
target_include_directories(pcg PUBLIC vendor/pcg/include)

add_library(squish STATIC
    vendor/squish/alpha.cpp
    vendor/squish/clusterfit.cpp
    vendor/squish/colourblock.cpp
    vendor/squish/colourfit.cpp
    vendor/squish/colourset.cpp
    vendor/squish/maths.cpp
    vendor/squish/rangefit.cpp
    vendor/squish/singlecolourfit.cpp
    vendor/squish/squish.cpp
)
target_include_directories(squish PUBLIC vendor/squish)

set(Impacto_Lib_Targets
    clHCA
    minilua
    pcg
    squish
)

if (NX OR EMSCRIPTEN)
    set(IMPACTO_DISABLE_VULKAN ON)
    set(IMPACTO_DISABLE_DX9 ON)
    set(IMPACTO_DISABLE_MMAP ON)
    set(BUILD_SHARED_LIBS OFF)
endif ()

if (UNIX AND NOT CYGWIN)
    set(IMPACTO_DISABLE_DX9 ON)
endif ()

if (NOT DEFINED IMPACTO_DISABLE_DISCORD)
    find_path(DISCORD_SOCIAL_SDK_INCLUDE_DIR discordpp.h
        HINTS "${DISCORD_SOCIAL_SDK_DIR}" ENV DISCORD_SOCIAL_SDK_DIR
        PATH_SUFFIXES include
    )
    cmake_path(GET DISCORD_SOCIAL_SDK_INCLUDE_DIR PARENT_PATH DiscordSocialSdk_Root)
    set(DiscordSocialSdk_Aar "${DiscordSocialSdk_Root}/lib/release/discord_partner_sdk.aar")

    if (WIN32)
        set(DiscordSocialSdk_Library "${DiscordSocialSdk_Root}/bin/release/discord_partner_sdk.dll")
    elseif (ANDROID)
        set(DiscordSocialSdk_Library "${PROJECT_BINARY_DIR}/discord_social_sdk/jni/${CMAKE_ANDROID_ARCH_ABI}/libdiscord_partner_sdk.so")
        if (EXISTS "${DiscordSocialSdk_Aar}")
            file(ARCHIVE_EXTRACT INPUT "${DiscordSocialSdk_Aar}"
                DESTINATION "${PROJECT_BINARY_DIR}/discord_social_sdk"
                PATTERNS "jni/${CMAKE_ANDROID_ARCH_ABI}/*"
            )
        endif ()
    elseif (APPLE OR LINUX)
        set(DiscordSocialSdk_Library "${DiscordSocialSdk_Root}/lib/release/libdiscord_partner_sdk${CMAKE_SHARED_LIBRARY_SUFFIX}")
    endif ()

    if (NOT EXISTS "${DiscordSocialSdk_Library}")
        message(STATUS "Discord Social SDK not found for this platform, disabling Discord Rich Presence (set DISCORD_SOCIAL_SDK_DIR to enable)")
        set(IMPACTO_DISABLE_DISCORD ON)
    endif ()
endif ()

if (NOT DEFINED IMPACTO_DISABLE_DISCORD)
    add_library(DiscordSocialSdk SHARED IMPORTED)
    set_target_properties(DiscordSocialSdk PROPERTIES
        IMPORTED_LOCATION "${DiscordSocialSdk_Library}"
        IMPORTED_IMPLIB "${DiscordSocialSdk_Root}/lib/release/discord_partner_sdk.lib"
        INTERFACE_INCLUDE_DIRECTORIES "${DISCORD_SOCIAL_SDK_INCLUDE_DIR}"
    )

    list(APPEND Impacto_Libs DiscordSocialSdk)
    list(APPEND Impacto_Src
        src/integration/discordpp.cpp
        src/integration/discordrichpresence.cpp
    )
else ()
    list(APPEND Impacto_Src src/integration/discordrichpresence_noop.cpp)
endif ()

if (IMPACTO_ASAN)
    if (CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
        message(STATUS "Enabling ASAN/UBSAN for clang")
        add_compile_options(-fsanitize=address,undefined)
        add_link_options(-fsanitize=address,undefined)
    elseif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        message(STATUS "Enabling ASAN/UBSAN for GCC")
        add_compile_options(-fsanitize=address,undefined)
        add_link_options(-fsanitize=address,undefined)
    elseif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        message(STATUS "Enabling ASAN for MSVC") # Only ASAN supported for MSVC on Windows
        add_compile_options(/fsanitize=address)
    else ()
        message(WARNING "Unknown compiler, not enabling ASAN and UBSAN")
    endif ()
else ()
    message(STATUS "NOT enabling ASAN and UBSAN, consider enabling them when developing")
endif ()


if(ANDROID OR NX)
    set(BUILD_SHARED_LIBS OFF)
    set(LIBATRAC9_BUILD_SHARED OFF)
endif()

if(NX)
    add_compile_definitions(__SWITCH__)
endif()

FetchContent_Declare(
    libatrac9
    GIT_TAG "master"
    GIT_REPOSITORY "https://github.com/Thealexbarney/LibAtrac9.git"
    PATCH_COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_SOURCE_DIR}/vendor/patches/LibAtrac9/CMakeLists.txt <SOURCE_DIR>/CMakeLists.txt
    SYSTEM
    EXCLUDE_FROM_ALL
)

FetchContent_Declare(
    magic_enum
    GIT_TAG "591b64351ea8442f8b8fa044ff335d6943e8e6e0"
    GIT_REPOSITORY "https://github.com/Neargye/magic_enum.git"
    SYSTEM
    EXCLUDE_FROM_ALL
)

FetchContent_MakeAvailable(libatrac9)
FetchContent_MakeAvailable(magic_enum)

if (NOT DEFINED IMPACTO_DISABLE_MMAP)
    list(APPEND Impacto_Src
        src/io/memorymappedfilestream.cpp
    )
    list(APPEND Impacto_Header
        src/io/memorymappedfilestream.h
    )
    list(APPEND Impacto_Include_Dirs
        vendor/mio
    )
endif ()

if (NOT DEFINED IMPACTO_DISABLE_IMGUI)
    FetchContent_Declare(
            ImGui
            GIT_REPOSITORY "https://github.com/ocornut/imgui.git"
            GIT_TAG "v1.92.9b-docking"
    )
    FetchContent_MakeAvailable(ImGui)
endif ()

if (WIN32)
    # Workaround for RelWithDebInfo builds not installing all the libraries
    set(CMAKE_MAP_IMPORTED_CONFIG_MINSIZEREL Release)
    set(CMAKE_MAP_IMPORTED_CONFIG_RELWITHDEBINFO Release)
endif ()

if (NOT NX) # avoid CMAKE_DL_LIBS for NX
    list(APPEND Impacto_Libs
        ${CMAKE_DL_LIBS}
    )
endif ()

list(APPEND Impacto_Include_Dirs ${CMAKE_CURRENT_SOURCE_DIR}/vendor)
list(APPEND Impacto_Include_Dirs ${CMAKE_CURRENT_SOURCE_DIR}/vendor/include)

if (NOT DEFINED IMPACTO_DISABLE_OPENGL)
    list(APPEND Impacto_Include_Dirs ${CMAKE_CURRENT_SOURCE_DIR}/vendor/glad/include)

    if (ANDROID OR NX)
        set(OpenGL_Libs
            OpenGL::GLES3
            OpenGL::EGL
        )
        set(OpenGL_Components
            GLES3
            EGL
        )
    else()
        set(OpenGL_Libs
            OpenGL::GL
        )
        set(OpenGL_Components
            OpenGL
        )
    endif ()
    find_package(OpenGL COMPONENTS ${OpenGL_Components})
    list(APPEND Impacto_Libs
        ${OpenGL_Libs}
    )
endif ()


if (NOT DEFINED IMPACTO_DISABLE_OPENAL)
    find_package(OpenAL CONFIG REQUIRED)

    list(APPEND Impacto_Libs
            ${OPENAL_LIBRARY}
    )

    list(APPEND Impacto_Src
        src/audio/openal/audiobackend.cpp
        src/audio/openal/openalaudiochannel.cpp
        src/audio/openal/ffmpegaudioplayer.cpp
    )
    list(APPEND Impacto_Header
        src/audio/openal/audiobackend.h
        src/audio/openal/openalaudiochannel.h
        src/audio/openal/audiocommon.h
        src/audio/openal/ffmpegaudioplayer.h
    )

    list(APPEND Impacto_Include_Dirs ${OPENAL_INCLUDE_DIR})
endif ()

if (EMSCRIPTEN)
    # BINARYEN_TRAP_MODE=clamp => https://groups.google.com/forum/#!topic/emscripten-discuss/IJr4ApiW_zU
    # duk_heap_alloc() errors without this
    # MAIN_MODULE=1 => SDL_GL_GetProcAddress falls back to dlsym() so we need dynamic linking support (...)

    set(IMPACTO_EMSCRIPTEN_BUILD_FLAGS "\
        -s USE_SDL=3 \
        -s USE_ZLIB=1 \
        -s USE_OGG=1 \
        -s USE_VORBIS=1 \
        -s WASM=1 \
        -s USE_WEBGL2=1 \
        -s MAIN_MODULE=2 \
        -s BINARYEN_TRAP_MODE=clamp \
        -s ALLOW_MEMORY_GROWTH=1 \
        -g4 \
        --preload-file ${CMAKE_CURRENT_SOURCE_DIR}/profiles@/profiles \
        --preload-file ${CMAKE_CURRENT_SOURCE_DIR}/games@/games \
        --preload-file ${CMAKE_CURRENT_SOURCE_DIR}/src/shaders@/shaders \
    ")
    if ("${CMAKE_BUILD_TYPE}" STREQUAL "Debug")
        set(IMPACTO_EMSCRIPTEN_BUILD_FLAGS "${IMPACTO_EMSCRIPTEN_BUILD_FLAGS} \
            -s GL_ASSERTIONS=1 \
            -s GL_DEBUG=1 \
        ")
    else ()
        set(IMPACTO_EMSCRIPTEN_BUILD_FLAGS "${IMPACTO_EMSCRIPTEN_BUILD_FLAGS} \
            -O3 \
        ")
    endif ()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${IMPACTO_EMSCRIPTEN_BUILD_FLAGS}")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${IMPACTO_EMSCRIPTEN_BUILD_FLAGS}")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${IMPACTO_EMSCRIPTEN_BUILD_FLAGS}")

    string(REPLACE "-O2" "" CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE}")
    string(REPLACE "-O2" "" CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE}")
    string(REPLACE "-O2" "" CMAKE_EXE_LINKER_FLAGS_RELEASE "${CMAKE_EXE_LINKER_FLAGS_RELEASE}")
    add_definitions(-DIMPACTO_OPENAL_HAVE_ALEXT)
else ()
    find_package(SDL3 CONFIG REQUIRED)
    find_package(ZLIB REQUIRED)

    set(SDL3_LIBRARIES
        "$<IF:$<TARGET_EXISTS:SDL3::SDL3>,SDL3::SDL3,SDL3::SDL3-static>"
    )
    find_package(Ogg CONFIG REQUIRED)
    find_package(Vorbis CONFIG REQUIRED)
    find_package(Opus CONFIG REQUIRED)
    find_package(WebP CONFIG REQUIRED)

    list(APPEND Impacto_Libs
        ${SDL3_LIBRARIES}
        ZLIB::ZLIB
        WebP::webp WebP::webpdecoder WebP::webpdemux
        Ogg::ogg
        Vorbis::vorbis
        Vorbis::vorbisfile
        Opus::opus
    )

    if (NX)
        list(APPEND Impacto_Libs
            EGL
            glapi
            drm_nouveau
            nx
        )
    endif ()

    add_definitions(-DIMPACTO_OPENAL_HAVE_ALEXT)
endif ()

list(APPEND Impacto_Include_Dirs ${SDL3_INCLUDE_DIRS})
list(APPEND Impacto_Include_Dirs ${WebP_INCLUDE_DIRS})

find_package(fmt CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(Boost REQUIRED COMPONENTS circular_buffer)
find_package(pugixml CONFIG REQUIRED)
find_package(unordered_dense CONFIG REQUIRED)
find_package(readerwriterqueue CONFIG REQUIRED)
find_package(concurrentqueue CONFIG REQUIRED)
find_package(utf8cpp CONFIG REQUIRED)
find_package(toml11 CONFIG REQUIRED)
find_package(Freetype CONFIG REQUIRED)
find_package(harfbuzz CONFIG REQUIRED)

list(APPEND Impacto_Libs
        fmt::fmt
        pugixml::pugixml
        atrac9
        unordered_dense::unordered_dense
        magic_enum
        glm::glm
        utf8cpp::utf8cpp
        concurrentqueue::concurrentqueue
        readerwriterqueue::readerwriterqueue
        Boost::circular_buffer
        toml11::toml11
        Freetype::Freetype
        harfbuzz::harfbuzz
)

if (NOT DEFINED IMPACTO_DISABLE_LIBASS)
    list(APPEND Impacto_Src src/subtitle/ass/subtitlerenderer.cpp)
    list(APPEND Impacto_Header src/subtitle/ass/subtitlerenderer.h)

    pkg_check_modules(ass REQUIRED IMPORTED_TARGET GLOBAL libass)
    # Libass links libc++ which overrides the static stllib linkage 
    if(ANDROID)
        get_target_property(ASS_LINK_LIBS PkgConfig::ass INTERFACE_LINK_LIBRARIES)
        set(CLEANED_ASS_LINK_LIBS "")
        foreach(LIB_PATH IN LISTS ASS_LINK_LIBS)
            get_filename_component(LIB_NAME "${LIB_PATH}" NAME)

            # Check if the filename starts with "libc++." or "libc++_"
            if(NOT ("${LIB_NAME}" MATCHES "^libc\\+\\+\\." OR "${LIB_NAME}" MATCHES "^libc\\+\\+_"))
                list(APPEND CLEANED_ASS_LINK_LIBS "${LIB_PATH}")
            endif()
        endforeach()

        set_target_properties(PkgConfig::ass PROPERTIES INTERFACE_LINK_LIBRARIES "${CLEANED_ASS_LINK_LIBS}")
    endif()
    list(APPEND Impacto_Libs
        PkgConfig::ass
    )

endif()

if (NOT DEFINED IMPACTO_DISABLE_IMGUI)
    set(imgui_src
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_demo.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_SOURCE_DIR}/misc/cpp/imgui_stdlib.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
        vendor/imgui_custom/imgui_scroll_drag.cpp
        vendor/imgui_custom/imgui_scroll_drag.h
    )
    set(imgui_Include_Dirs
        ${imgui_SOURCE_DIR}
        ${imgui_SOURCE_DIR}/backends
        vendor/imgui_custom
    )

    list(APPEND Impacto_Src src/debugmenu.cpp)
    list(APPEND Impacto_Header src/debugmenu.h)

    list(APPEND Impacto_Src
        src/profile/overlay/overlay.cpp

        src/overlay/overlay.cpp
        src/overlay/updater.cpp
        src/overlay/utils.cpp

        src/overlay/aboutpage.cpp
        src/overlay/achievementspage.cpp
        src/overlay/enhancementspage.cpp
        src/overlay/helppage.cpp
        src/overlay/settingspage.cpp

        src/overlay/notification/toastnotification.cpp
        src/overlay/notification/achievementnotification.cpp
    )
    list(APPEND Impacto_Header
        src/profile/overlay/overlay.h

        src/overlay/overlay.h
        src/overlay/updater.h
        src/overlay/utils.h

        src/overlay/aboutpage.h
        src/overlay/achievementspage.h
        src/overlay/enhancementspage.h
        src/overlay/helppage.h
        src/overlay/settingspage.h

        src/overlay/notification/toastnotification.h
        src/overlay/notification/achievementnotification.h
    )

    if (NOT DEFINED IMPACTO_DISABLE_OPENGL)
        list(APPEND imgui_src
            vendor/imgui_custom/backends/imgui_impl_opengl3.cpp
        )
        list(APPEND imgui_Include_Dirs
            vendor/imgui_custom/backends
        )
    endif ()

    if (NOT DEFINED IMPACTO_DISABLE_VULKAN)
        list(APPEND imgui_src
            ${imgui_SOURCE_DIR}/backends/imgui_impl_vulkan.cpp
        )
    endif ()

    if (NOT DEFINED IMPACTO_DISABLE_DX9)
        list(APPEND imgui_src
            ${imgui_SOURCE_DIR}/backends/imgui_impl_dx9.cpp
        )
    endif ()

    add_library(imgui STATIC ${imgui_src})
    target_include_directories(imgui
        PUBLIC ${imgui_Include_Dirs}
        PRIVATE ${SDL3_INCLUDE_DIRS}
    )


    target_compile_definitions(imgui PUBLIC IMGUI_DEFINE_MATH_OPERATORS)

    if (NX)
        target_compile_definitions(imgui PRIVATE IMGUI_DISABLE_DEFAULT_SHELL_FUNCTIONS=1)
    endif ()

    target_link_libraries(imgui PRIVATE ${SDL3_LIBRARIES} ${OpenGL_Libs})

    list(APPEND Impacto_Lib_Targets imgui)
endif ()

if (NOT DEFINED IMPACTO_DISABLE_OPENGL)
    list(APPEND Impacto_Src
        src/renderer/opengl/window.cpp
        src/renderer/opengl/renderer.cpp
        src/renderer/opengl/shader.cpp
        src/renderer/opengl/glc.cpp
        src/renderer/opengl/yuvframe.cpp
        src/renderer/opengl/nv12frame.cpp
        src/renderer/opengl/3d/renderable3d.cpp
        src/renderer/opengl/3d/scene.cpp

        vendor/glad/src/glad.c
    )
    list(APPEND Impacto_Header
        src/renderer/opengl/window.h
        src/renderer/opengl/renderer.h
        src/renderer/opengl/shader.h
        src/renderer/opengl/glc.h
        src/renderer/opengl/yuvframe.h
        src/renderer/opengl/nv12frame.h
        src/renderer/opengl/3d/renderable3d.h
        src/renderer/opengl/3d/scene.h
    )

endif ()

if (NOT DEFINED IMPACTO_DISABLE_FFMPEG)
    list(APPEND Impacto_Src
        src/video/ffmpegplayer.cpp
        src/video/ffmpegstream.cpp
        src/subtitle/ffmpegsubtitlehelper.cpp
    )
    list(APPEND Impacto_Header
        src/video/ffmpegplayer.h
        src/video/ffmpegstream.h
        src/subtitle/ffmpegsubtitlehelper.h
    )


    find_package(FFMPEG REQUIRED)
    list(APPEND Impacto_Include_Dirs ${FFMPEG_INCLUDE_DIRS})
    list(APPEND Impacto_Libs ${FFMPEG_LIBRARIES})

    find_package(avcpp CONFIG REQUIRED)
    list(APPEND Impacto_Libs
        avcpp::avcpp
        avcpp::FFmpeg
    )

    list(APPEND Impacto_Include_Dirs ${FFMPEG_INCLUDE_DIRS})
    list(APPEND Impacto_Libs ${FFMPEG_LIBRARIES})
    pkg_check_modules(dav1d REQUIRED IMPORTED_TARGET dav1d)
    list(APPEND Impacto_Libs PkgConfig::dav1d)
    if(ANDROID)
        find_library(mediandk-lib mediandk)
        list(APPEND Impacto_Libs ${mediandk-lib})
    endif()
endif ()

if (NOT DEFINED IMPACTO_DISABLE_MSPACK)
    add_library(mspack STATIC
        vendor/mspack/lzxd.c
        vendor/mspack/system.c
    )
    target_include_directories(mspack PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/vendor/mspack)
    target_compile_definitions(mspack PUBLIC HAVE_INTTYPES_H=1)
    list(APPEND Impacto_Lib_Targets mspack)

    list(APPEND Impacto_Src src/io/lzxstream.cpp)
    list(APPEND Impacto_Header src/io/lzxstream.h)
endif ()

if (NOT DEFINED IMPACTO_DISABLE_VULKAN)
    list(APPEND Impacto_Src
        src/renderer/vulkan/window.cpp
        src/renderer/vulkan/renderer.cpp
        src/renderer/vulkan/pipeline.cpp
        src/renderer/vulkan/utils.cpp
        src/renderer/vulkan/yuvframe.cpp
        src/renderer/vulkan/nv12frame.cpp
        src/renderer/vulkan/3d/renderable3d.cpp
        src/renderer/vulkan/3d/scene.cpp
    )
    list(APPEND Impacto_Header
        src/renderer/vulkan/window.h
        src/renderer/vulkan/renderer.h
        src/renderer/vulkan/pipeline.h
        src/renderer/vulkan/utils.h
        src/renderer/vulkan/yuvframe.h
        src/renderer/vulkan/nv12frame.h
        src/renderer/vulkan/3d/renderable3d.h
        src/renderer/vulkan/3d/scene.h
    )

    find_package(Vulkan REQUIRED)

    list(APPEND Impacto_Libs
            ${Vulkan_LIBRARIES}
    )
    list(APPEND Impacto_Include_Dirs ${Vulkan_INCLUDE_DIRS})
endif ()

if (NOT DEFINED IMPACTO_DISABLE_DX9)
    list(APPEND Impacto_Src
        src/renderer/dx9/renderer.cpp
        src/renderer/dx9/window.cpp
        src/renderer/dx9/shader.cpp
        src/renderer/dx9/yuvframe.cpp
        src/renderer/dx9/nv12frame.cpp
        src/renderer/dx9/3d/scene.cpp
        src/renderer/dx9/3d/renderable3d.cpp
    )
    list(APPEND Impacto_Header
        src/renderer/dx9/utils.h
        src/renderer/dx9/renderer.h
        src/renderer/dx9/window.h
        src/renderer/dx9/shader.h
        src/renderer/dx9/yuvframe.h
        src/renderer/dx9/nv12frame.h
        src/renderer/dx9/3d/scene.h
        src/renderer/dx9/3d/renderable3d.h
    )

    list(APPEND Impacto_Libs
            d3d9
            d3dcompiler
    )
endif ()

if (APPLE)
    list(APPEND Impacto_Src
        macos/renderer/window.mm
    )
    set_source_files_properties(
        macos/renderer/window
        PROPERTIES
        SKIP_PRECOMPILE_HEADERS ON
        COMPILE_FLAGS "-std=c++20" 
    )
    find_library(COCOA_LIBRARY Cocoa REQUIRED)
    list(APPEND Impacto_Libs ${COCOA_LIBRARY})
endif ()

configure_file(src/version.h.in ${PROJECT_BINARY_DIR}/include/version.h)

if(ANDROID)
    add_library(impacto SHARED ${Impacto_Src} ${Impacto_Header})
    target_link_options(impacto PRIVATE "LINKER:--build-id=sha1")
elseif(APPLE)
    add_executable(impacto MACOSX_BUNDLE ${Impacto_Src} ${Impacto_Header})
else()
    add_executable(impacto ${Impacto_Src} ${Impacto_Header})
endif()

if (APPLE)
    set(MACOSX_BUNDLE_ICON_FILE icon.icns)
    set(APP_ICON_MACOS "${CMAKE_SOURCE_DIR}/resources/common/icons/icon.icns")
    set_source_files_properties(${APP_ICON_MACOS} PROPERTIES
            MACOSX_PACKAGE_LOCATION "Resources"
    )
    target_sources(impacto PRIVATE ${APP_ICON_MACOS})

    set_target_properties(
        impacto
        PROPERTIES
        OUTPUT_NAME "Impacto"
        MACOSX_BUNDLE_BUNDLE_NAME "Impacto"
        MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}"
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.committeeofzero.impacto"
        MACOSX_BUNDLE_ICON_FILE "icon.icns"
        MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/macos/Impacto.plist.in"
        INSTALL_RPATH "@executable_path/../Frameworks"
        BUILD_WITH_INSTALL_RPATH TRUE
    )
endif()

set_property(TARGET impacto PROPERTY COMPILE_WARNING_AS_ERROR ON)

if(MSVC)
    set_property(TARGET impacto PROPERTY WIN32_EXECUTABLE TRUE)
endIf()

list(APPEND Impacto_Libs ${Impacto_Lib_Targets})
target_link_libraries(impacto PRIVATE ${Impacto_Libs})

target_compile_options(impacto PRIVATE "$<$<C_COMPILER_ID:MSVC>:/utf-8>")
target_compile_options(impacto PRIVATE "$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")

if (IMPACTO_WARNINGS)
    if (CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
        message(STATUS "Enabling warnings for clang")
        target_compile_options(impacto PRIVATE -Wall -Wextra -Wno-unused-parameter -Wno-nullability-completeness)
    elseif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        message(STATUS "Enabling warnings for GCC")
        target_compile_options(impacto PRIVATE -Wall -Wextra -Wno-unused-parameter)
    elseif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        message(STATUS "Enabling warnings for MSVC")
        target_compile_options(impacto PRIVATE /W4 /external:anglebrackets /external:W0 /wd4100 /wd4324 /w15038 /w44388 /w44062 /wd4702)
    else ()
        message(WARNING "Unknown compiler, not enabling warnings")
    endif ()
else ()
    message(STATUS "NOT enabling compiler warnings, consider enabling them when developing")
endif ()

# compiler/dependency configuration
target_compile_options(impacto PRIVATE ${Impacto_Compile_Options})
set_property(TARGET impacto ${Impacto_Lib_Targets} PROPERTY CXX_STANDARD 20)
set_property(TARGET impacto PROPERTY CXX_SCAN_FOR_MODULES OFF)

# Hot reload for MSVC
if(NOT IMPACTO_ASAN)
    set_property(TARGET impacto PROPERTY MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

if (EMSCRIPTEN)
    set(CMAKE_EXECUTABLE_SUFFIX ".html")
endif ()

if (NX)
    add_definitions(-DENV64BIT)
else ()
    if (CMAKE_SIZEOF_VOID_P EQUAL 8)
        add_definitions(-DENV64BIT)
    else ()
        add_definitions(-DENV32BIT)
        endif ()
endif ()

add_definitions(-DGLM_FORCE_RADIANS) # lol

# target configuration

if ("${CMAKE_BUILD_TYPE}" STREQUAL "Debug")
    set(IMPACTO_ENABLE_SLOW_LOG_DEFAULT ON)
    set(IMPACTO_GL_DEBUG_DEFAULT ON)
else ()
    set(IMPACTO_ENABLE_SLOW_LOG_DEFAULT OFF)
    set(IMPACTO_GL_DEBUG_DEFAULT OFF)
endif ()

option(IMPACTO_ENABLE_SLOW_LOG
"Compile log statements that get hit very frequently or are in a hot path"
${IMPACTO_ENABLE_SLOW_LOG_DEFAULT})
option(IMPACTO_GL_DEBUG
"Use an OpenGL debug context and log messages"
${IMPACTO_GL_DEBUG_DEFAULT})

option(IMPACTO_HAVE_THREADS "Multithreading support" ON)
option(IMPACTO_USE_SDL_HIGHDPI "High DPI support" ON)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

configure_file(src/config.h.in ${PROJECT_BINARY_DIR}/include/config.h)
target_include_directories(impacto SYSTEM BEFORE PRIVATE ${Impacto_Include_Dirs})
target_include_directories(impacto PRIVATE ${PROJECT_BINARY_DIR}/include)

target_precompile_headers(impacto PRIVATE
    "$<$<COMPILE_LANGUAGE:CXX>:${CMAKE_SOURCE_DIR}/src/pch.h>"
)

# binary install

if (ANDROID)
    install(TARGETS impacto LIBRARY DESTINATION ${CMAKE_SOURCE_DIR}/android/app/src/main/jniLibs/${CMAKE_ANDROID_ARCH_ABI})
    if (NOT DEFINED IMPACTO_DISABLE_DISCORD)
        install(FILES "${DiscordSocialSdk_Aar}" DESTINATION ${CMAKE_SOURCE_DIR}/android/app/libs)
    endif ()
elseif (NX)
    find_program(ELF2NRO elf2nro HINTS "$ENV{DEVKITPRO}/tools/bin")
    find_program(NACPTOOL nacptool HINTS "$ENV{DEVKITPRO}/tools/bin")

    if (NOT ELF2NRO OR NOT NACPTOOL)
        message(FATAL_ERROR "elf2nro/nacptool not found")
    endif()

    set(IMPACTO_NACP "${CMAKE_CURRENT_BINARY_DIR}/impacto.nacp")
    set(IMPACTO_NRO  "${CMAKE_CURRENT_BINARY_DIR}/impacto.nro")

    add_custom_command(
        OUTPUT ${IMPACTO_NACP}
        COMMAND ${NACPTOOL} --create "Impacto" "Committee of Zero" "${APP_VERSION}" ${IMPACTO_NACP}
        VERBATIM
    )

    add_custom_command(
        OUTPUT ${IMPACTO_NRO}
        COMMAND ${ELF2NRO} $<TARGET_FILE:impacto> ${IMPACTO_NRO}
                --nacp=${IMPACTO_NACP}
                --icon=${CMAKE_SOURCE_DIR}/resources/common/icons/icon.jpg
        DEPENDS impacto ${IMPACTO_NACP}
        VERBATIM
    )

    add_custom_target(impacto_nro ALL DEPENDS ${IMPACTO_NRO})

    install(FILES ${IMPACTO_NRO} DESTINATION .)
elseif (WIN32)
    install(TARGETS impacto RUNTIME DESTINATION .)
    install(FILES $<TARGET_RUNTIME_DLLS:impacto> DESTINATION .)
    x_vcpkg_install_local_dependencies(TARGETS impacto DESTINATION .)
elseif(APPLE)
    install(TARGETS impacto
            BUNDLE  DESTINATION .
            RUNTIME DESTINATION .
            RESOURCE DESTINATION .
    )
    install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/src/shaders"
        DESTINATION "Impacto.app/Contents/Resources/"
    )
    install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/resources"
        DESTINATION "Impacto.app/Contents/Resources/"
    )
    install(TARGETS atrac9
            LIBRARY DESTINATION Impacto.app/Contents/Frameworks
    )
    if (NOT DEFINED IMPACTO_DISABLE_DISCORD)
        install(FILES $<TARGET_FILE:DiscordSocialSdk> DESTINATION Impacto.app/Contents/Frameworks)
    endif ()
else()
    if (LINUX)
        set_property(
            TARGET impacto
            PROPERTY INSTALL_RPATH
            "$ORIGIN/"
            "$ORIGIN/lib"
            )
    endif()

    LIST(APPEND post_exclude_regexes "^/lib" "^/usr" "^/bin" "libvulkan\\.so(\\..*)?")
    install(TARGETS impacto atrac9
        RUNTIME_DEPENDENCIES
        POST_EXCLUDE_REGEXES ${post_exclude_regexes}
        RUNTIME DESTINATION .
        LIBRARY DESTINATION ./lib
        FRAMEWORK DESTINATION ./lib
    )
endif ()

# asset install

if (NOT ANDROID)
    if(NOT APPLE)
        install(DIRECTORY src/shaders DESTINATION .)
        install(DIRECTORY resources DESTINATION .)
    endif()
    install(DIRECTORY profiles DESTINATION .)
    install(FILES gamedefinitions.lua DESTINATION .)

    if (EXISTS ${CMAKE_SOURCE_DIR}/basepaths.lua)
        install(FILES ${CMAKE_SOURCE_DIR}/basepaths.lua DESTINATION .)
    else()
        install(FILES ${CMAKE_SOURCE_DIR}/basepaths.lua.sample DESTINATION . RENAME basepaths.lua)
    endif()
else()
    install(DIRECTORY src/shaders DESTINATION ${CMAKE_SOURCE_DIR}/android/app/src/main/assets)
    install(DIRECTORY profiles DESTINATION ${CMAKE_SOURCE_DIR}/android/app/src/main/assets)
    install(DIRECTORY resources DESTINATION ${CMAKE_SOURCE_DIR}/android/app/src/main/assets PATTERN "*/gamedata/*" EXCLUDE)
    install(FILES gamedefinitions.lua DESTINATION ${CMAKE_SOURCE_DIR}/android/app/src/main/assets)
endif()


