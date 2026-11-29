@ Pokémon: Folclore — Centro Pokémon do Pequizal.

FolclorePequizal_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolclorePequizal_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

FolclorePequizal_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_FOLCLORE_PEQUIZAL
	end

FolclorePequizal_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_FOLCLORE_PEQUIZAL_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end
