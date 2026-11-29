@ Pokémon: Folclore — Centro Pokémon da Vila Candeia.

FolcloreVilaCandeia_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreVilaCandeia_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

FolcloreVilaCandeia_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_FOLCLORE_CANDEIA
	end

FolcloreVilaCandeia_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_FOLCLORE_CANDEIA_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end
