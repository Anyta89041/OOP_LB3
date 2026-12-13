#pragma once
#include "Position.h"
enum class Action { Up,Down,Left,Right,Ability,Item,EndTurn,View,Save,Load,Menu,NewAbility,Upgrade,Quit,Invalid };
struct Command { Action action=Action::Invalid; int index=0; Position target{-1,-1}; };
