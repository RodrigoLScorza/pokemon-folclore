@ Pokémon: Folclore — térreo da casa do protagonista (o pai, Rodrigo, cura o time).

FolcloreCasa1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreCasa1F_OnTransition
	.byte 0

FolcloreCasa1F_OnTransition:
	setrespawn HEAL_LOCATION_FOLCLORE_CASA
	end

FolcloreCasa1F_EventScript_Pai::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, FolcloreCasa1F_EventScript_PaiCura
	msgbox FolcloreCasa1F_Text_PaiAntes, MSGBOX_DEFAULT
	release
	end

FolcloreCasa1F_EventScript_PaiCura::
	msgbox FolcloreCasa1F_Text_PaiDescansa, MSGBOX_DEFAULT
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox FolcloreCasa1F_Text_PaiBoaSorte, MSGBOX_DEFAULT
	release
	end

FolcloreCasa1F_EventScript_TV::
	msgbox FolcloreCasa1F_Text_TV, MSGBOX_SIGN
	end

FolcloreCasa1F_Text_PaiAntes:
	.string "PAI: Café? Não dá tempo, não!\p"
	.string "A SCORZA fica na CIDADE IPÊ, depois\n"
	.string "da ROTA 1. Vai lá e capricha!$"

FolcloreCasa1F_Text_PaiDescansa:
	.string "PAI: Olha só, você já tem um\n"
	.string "parceiro! Descansem um pouco aqui.$"

FolcloreCasa1F_Text_PaiBoaSorte:
	.string "PAI: Prontinho, novos em folha.\n"
	.string "Boa sorte, {PLAYER}!$"

FolcloreCasa1F_Text_TV:
	.string "Está passando o boletim da SCORZA:\p"
	.string "“Pesquisadores estudam as lendas da\n"
	.string "região de Pindorama...”$"
