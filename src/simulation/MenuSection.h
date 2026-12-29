#pragma once
#include "common/String.h"

struct menu_section
{
	String::value_type icon;
	String name;
	int itemcount;
	int doshow;
};

constexpr int SC_WALL       =  0;
constexpr int SC_ELEC       =  1;
constexpr int SC_POWERED    =  2;
constexpr int SC_ELECTROMAG =  3;
constexpr int SC_SENSOR     =  4;
constexpr int SC_FORCE      =  5;
constexpr int SC_EXPLOSIVE  =  6;
constexpr int SC_GAS        =  7;
constexpr int SC_LIQUID     =  8;
constexpr int SC_POWDERS    =  9;
constexpr int SC_SOLIDS     = 10;
constexpr int SC_ORGANIC    = 11;
constexpr int SC_SPACE      = 12;
constexpr int SC_NUCLEAR    = 13;
constexpr int SC_SPECIAL    = 14;
constexpr int SC_CRACKER2   = 15;
constexpr int SC_LIFE       = 16;
constexpr int SC_TOOL       = 17;
constexpr int SC_FAVORITES  = 18;
constexpr int SC_DECO       = 19;
// Below is hidden
constexpr int SC_CRACKER    = 20;
constexpr int SC_TOTAL      = 20;
