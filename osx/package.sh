#!/bin/sh
hdiutil create -srcfolder dist_osx -format UDZO -imagekey zlib-level=9 flow_player.dmg -fs HFS+ -volname flow_player
