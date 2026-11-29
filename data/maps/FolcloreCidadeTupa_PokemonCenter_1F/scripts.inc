@ Pokémon: Folclore — Centro Pokémon da Cidade Tupã.

FolcloreCidadeTupa_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreCidadeTupa_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

FolcloreCidadeTupa_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_FOLCLORE_TUPA
	end

FolcloreCidadeTupa_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_FOLCLORE_TUPA_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end
