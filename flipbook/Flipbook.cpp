// Flipbook.cpp - ECHOSCAPE Flipbook for Akai MPC: Chop Lab's 2,100 chop recipes as a plugin of their own.
//
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 ECHOSCAPE
//
// Load a loop, pick a recipe, and it is chopped and rearranged in time with the MPC. The engine and the MPC side are Chop Lab's
// (../engine, ../mpc/ChopLab.cpp); this plugin has its own name, number and pages (skin/), and starts with a recipe already playing.
// The number (uid) is permanent: MPC projects find the plugin by it.
#define CHOP_PLUGIN_NAME "Flipbook"
#define CHOP_PLUGIN_UID MPC_FOURCC('E', 'c', 'F', 'b')   // == "uid" in plugin.json
#define CHOP_PLUGIN_VERSION 1000
#define CHOP_FIRST_RECIPE 1
#include "../mpc/ChopLab.cpp"
