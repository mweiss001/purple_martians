cmake_minimum_required(VERSION 4.1)
project(pm)

set(CMAKE_CXX_STANDARD 20)

#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -static")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wno-unused-parameter -pedantic -static")




if (WIN32)
    set(ALLEGRO_ROOT_DIR "C:/allegro")
    include_directories(${ALLEGRO_ROOT_DIR}/include)
    link_directories(${ALLEGRO_ROOT_DIR}/lib)


elseif (UNIX AND NOT APPLE)
#    set(ALLEGRO_ROOT_DIR "/home/m/dev/allegro5")

    # Find pkg-config
    find_package(PkgConfig REQUIRED)

    # Search for Allegro 5 (core and standard addons)
    pkg_check_modules(ALLEGRO REQUIRED
            allegro_monolith-5
    )


endif()









add_executable(pm
        src/icon.rc
        src/libnet.h
        src/pm.h
        src/main.cpp
        src/mwBitmap.cpp
        src/mwBitmap.h
        src/mwBitmapTools.cpp
        src/mwBitmapTools.h
        src/mwBottomMessage.cpp
        src/mwBottomMessage.h
        src/mwCodeStats.cpp
        src/mwCodeStats.h
        src/mwColor.cpp
        src/mwColor.h
        src/mwConfig.cpp
        src/mwConfig.h
        src/mwDemoMode.cpp
        src/mwDemoMode.h
        src/mwDemoRecord.cpp
        src/mwDemoRecord.h
        src/mwDisplay.cpp
        src/mwDisplay.h
        src/mwDrawSequence.cpp
        src/mwDrawSequence.h
        src/mwEnemy.cpp
        src/mwEnemy.h
        src/mwEnemyArchwagon.cpp
        src/mwEnemyCannon.cpp
        src/mwEnemyCloner.cpp
        src/mwEnemyEditorFnx.cpp
        src/mwEnemyFlapper.cpp
        src/mwEnemyFnx.cpp
        src/mwEnemyJumpworm.cpp
        src/mwEnemyTrakbot.cpp
        src/mwEnemyVinePod.cpp
        src/mwEventQueue.cpp
        src/mwEventQueue.h
        src/mwFileIterator.cpp
        src/mwFileIterator.h
        src/mwFont.cpp
        src/mwFont.h
        src/mwGameEvent.cpp
        src/mwGameEvent.h
        src/mwGameMoves.cpp
        src/mwGameMoves.h
        src/mwGlobalLevelTool.cpp
        src/mwGlobalLevelTool.h
        src/mwGmInfo.cpp
        src/mwGmInfo.h
        src/mwGraph.cpp
        src/mwGraph.h
        src/mwHelp.cpp
        src/mwHelp.h
        src/mwInput.cpp
        src/mwInput.h
        src/mwItem.cpp
        src/mwItem.h
        src/mwItemBombRocket.cpp
        src/mwItemDoor.cpp
        src/mwItemEditorFnx.cpp
        src/mwItemKeySwitch.cpp
        src/mwItemMessage.cpp
        src/mwItemStartExitGate.cpp
        src/mwItemTrigger.cpp
        src/mwLevel.cpp
        src/mwLevel.h
        src/mwLevelData.cpp
        src/mwLevelDataStats.cpp
        src/mwLift.cpp
        src/mwLift.h
        src/mwLog.cpp
        src/mwLog.h
        src/mwLogGraph.cpp
        src/mwLogo.cpp
        src/mwLogo.h
        src/mwLogViewer.cpp
        src/mwLoop.cpp
        src/mwLoop.h
        src/mwLoopRemoteControl.cpp
        src/mwMain.cpp
        src/mwMain.h
        src/mwMainArgs.cpp
        src/mwMenu.cpp
        src/mwMenu.h
        src/mwMiscFnx.cpp
        src/mwMiscFnx.h
        src/mwMulticolorLine.cpp
        src/mwMulticolorLine.h
        src/mwNetgame.cpp
        src/mwNetgame.h
        src/mwNetgameClient.cpp
        src/mwNetgameServer.cpp
        src/mwNetgameServerFileTransfer.cpp
        src/mwNetgameServerSession.cpp
        src/mwPacketBuffer.cpp
        src/mwPacketBuffer.h
        src/mwPlayer.cpp
        src/mwPlayer.h
        src/mwQuickGraph.cpp
        src/mwQuickGraph.h
        src/mwQuickGraph2.cpp
        src/mwQuickGraph2.h
        src/mwRollingAverage.cpp
        src/mwRollingAverage.h
        src/mwScreen.cpp
        src/mwScreen.h
        src/mwScreenOverlay.cpp
        src/mwScreenOverlayDemoControls.cpp
        src/mwSettings.cpp
        src/mwSettings.h
        src/mwShot.cpp
        src/mwShot.h
        src/mwSolid.cpp
        src/mwSolid.h
        src/mwSound.cpp
        src/mwSound.h
        src/mwSql.cpp
        src/mwSql.h
        src/mwStateHistory.cpp
        src/mwStateHistory.h
        src/mwTally.cpp
        src/mwTally.h
        src/mwTileHelper.cpp
        src/mwTileHelper.h
        src/mwTriggerEvent.cpp
        src/mwTriggerEvent.h
        src/mwVisualLevel.cpp
        src/mwVisualLevel.h
        src/mwWidget.cpp
        src/mwWidget.h
        src/mwWindow.cpp
        src/mwWindow.h
        src/mwWindowManager.cpp
        src/mwWindowManager.h

        src/sqlite3.c
        src/sqlite3.h
        src/mwTileSets.cpp
        src/mwTileSets.h
        src/mwSelectionWindow.cpp
        src/mwSelectionWindow.h
        src/mwTileEditor.cpp
        src/mwTileEditor.h
        src/mwLevelIcons.cpp
        src/mwLevelIcons.h
        src/mwTileHelper.h
        src/mwWidgetDropDown.cpp
        src/mwEditSelection.cpp
        src/mwEditSelection.h
        src/mwRect.h
        src/mwEditorMain.cpp
        src/mwEditorMain.h
        src/mwGroupEdit.cpp
        src/mwGroupEdit.h
        src/mwObjectViewer.cpp
        src/mwObjectViewer.h
        src/mwLevelEditor.cpp
        src/mwLevelEditor.h
        src/mwDemoRecordGDT.cpp
        src/mwDemoRecordGMList.cpp
        src/mwDemoRecordRangeTools.cpp
        src/mwDemoRecordSections.cpp
        src/mwDemoRecordTransport.cpp
        src/mwDemoRecordFileDetails.cpp
        src/mwDemoRecordTimeline.cpp
        src/mwLoadSelectionDialog.cpp
        src/mwLoadSelectionDialog.h
        src/mwListBox.cpp
        src/mwListBox.h
        src/mwWidgetSlider.cpp
        src/mwWidgetCustom.cpp
        src/mwGameState.cpp
        src/mwGameState.h
        src/mwMessageText.h
        src/mwMessageText.cpp
        src/mwTransitions.cpp
        src/mwTransitions.h
        src/mwProfile.h
        src/mwNetgameClientFileTransfer.cpp
)



if (WIN32)

target_link_libraries(pm
        allegro_monolith-static
        dumb
        freetype
        png16
        zlib
        dsound
        gdiplus
        uuid
        kernel32
        winmm
        psapi
        opengl32
        glu32
        user32
        comdlg32
        gdi32
        shell32
        ole32
        advapi32
        ws2_32
        shlwapi
        jpeg
        webp
        webpdecoder
        FLAC
        theoradec
        vorbisfile
        vorbis
        opusfile
        opus
        ogg
        openmpt
        sharpyuv
        net
        wsock32
)

elseif (UNIX AND NOT APPLE)



    # Include directories and link libraries ttt
    target_include_directories(pm PRIVATE ${ALLEGRO_INCLUDE_DIRS})
    target_link_libraries(pm PRIVATE ${ALLEGRO_LIBRARIES})
    target_compile_options(pm PRIVATE ${ALLEGRO_CFLAGS_OTHER})



endif()



set_target_properties(pm PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR}
        RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_SOURCE_DIR}
)















