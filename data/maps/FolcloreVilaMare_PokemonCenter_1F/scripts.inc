@ Pokémon: Folclore — Centro Pokémon da Vila Maré.

FolcloreVilaMare_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreVilaMare_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

FolcloreVilaMare_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_FOLCLORE_VILA_MARE
	end

FolcloreVilaMare_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_FOLCLORE_MARE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

FolcloreVilaMare_PokemonCenter_1F_EventScript_Marinheiro::
	msgbox FolcloreVilaMare_PokemonCenter_1F_Text_Marinheiro, MSGBOX_NPC
	end

FolcloreVilaMare_PokemonCenter_1F_Text_Marinheiro:
	.string "Os barcos não saem enquanto o\n"
	.string "mangue estiver desse jeito.$"
