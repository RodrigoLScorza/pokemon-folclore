@ Pokémon: Folclore — Centro Pokémon de Brasa Alta.

FolcloreBrasaAlta_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreBrasaAlta_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

FolcloreBrasaAlta_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_FOLCLORE_BRASA
	end

FolcloreBrasaAlta_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_FOLCLORE_BRASA_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end
