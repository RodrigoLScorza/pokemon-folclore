@ Pokémon: Folclore — Centro Pokémon .

FolcloreItapua_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreItapua_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

FolcloreItapua_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_FOLCLORE_ITAPUA
	end

FolcloreItapua_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_FOLCLORE_ITAPUA_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end
