@ Pokémon: Folclore — Centro Pokémon da Cidade Ipê.

FolcloreCidadeIpe_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreCidadeIpe_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

FolcloreCidadeIpe_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_FOLCLORE_CIDADE_IPE
	end

FolcloreCidadeIpe_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_FOLCLORE_IPE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

FolcloreCidadeIpe_PokemonCenter_1F_EventScript_Senhor::
	msgbox FolcloreCidadeIpe_PokemonCenter_1F_Text_Senhor, MSGBOX_NPC
	end

FolcloreCidadeIpe_PokemonCenter_1F_Text_Senhor:
	.string "Este Centro Pokémon fica aberto\n"
	.string "dia e noite.\p"
	.string "Até os pesquisadores da SCORZA\n"
	.string "vêm descansar aqui.$"
