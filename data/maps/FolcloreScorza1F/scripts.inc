@ Pokémon: Folclore — sede da Scorza Corporation: a Dra. Jacira entrega o inicial.

FolcloreScorza1F_MapScripts::
	.byte 0

FolcloreScorza1F_EventScript_Jacira::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, FolcloreScorza1F_EventScript_JaciraDepois
	msgbox FolcloreScorza1F_Text_JaciraBemVindo, MSGBOX_DEFAULT
	closemessage
	special ChooseStarterFolclore
	waitstate
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_ADVENTURE_STARTED
	removeobject LOCALID_FOLCLORE_BOLA_1
	removeobject LOCALID_FOLCLORE_BOLA_2
	removeobject LOCALID_FOLCLORE_BOLA_3
	msgbox FolcloreScorza1F_Text_JaciraEscolha, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 5
	msgbox FolcloreScorza1F_Text_JaciraMissao, MSGBOX_DEFAULT
	release
	end

FolcloreScorza1F_EventScript_JaciraDepois::
	msgbox FolcloreScorza1F_Text_JaciraDepois, MSGBOX_DEFAULT
	release
	end


FolcloreScorza1F_EventScript_Cientista1::
	msgbox FolcloreScorza1F_Text_Cientista1, MSGBOX_NPC
	end

FolcloreScorza1F_EventScript_Cientista2::
	msgbox FolcloreScorza1F_Text_Cientista2, MSGBOX_NPC
	end

FolcloreScorza1F_EventScript_Recepcao::
	msgbox FolcloreScorza1F_Text_Recepcao, MSGBOX_NPC
	end

FolcloreScorza1F_EventScript_Maquina::
	msgbox FolcloreScorza1F_Text_Maquina, MSGBOX_SIGN
	end

FolcloreScorza1F_EventScript_Estante::
	msgbox FolcloreScorza1F_Text_Estante, MSGBOX_SIGN
	end

FolcloreScorza1F_Text_JaciraBemVindo:
	.string "Então você é {PLAYER}! Eu sou a\n"
	.string "DRA. JACIRA, sua supervisora.\p"
	.string "Boas-vindas à SCORZA CORPORATION!\n"
	.string "Aqui a gente estuda os Pokémon e\l"
	.string "as lendas de Pindorama.\p"
	.string "Todo pesquisador precisa de um\n"
	.string "parceiro. Escolha um destes três.$"

FolcloreScorza1F_Text_JaciraEscolha:
	.string "Ótima escolha! Cuide bem dele, e\n"
	.string "ele vai cuidar de você.\p"
	.string "Leve estas Poké Balls. Toda\n"
	.string "pesquisa começa com um bom registro!$"

FolcloreScorza1F_Text_JaciraMissao:
	.string "Sua primeira missão: catalogar os\n"
	.string "Pokémon da TRILHA DOS PÉS VIRADOS.\p"
	.string "O guia da trilha espera no fim\n"
	.string "da ROTA 2, a leste da cidade.\p"
	.string "Dizem que lá as pegadas andam ao\n"
	.string "contrário... Mas isso é só lenda.\l"
	.string "Eu acho.$"

FolcloreScorza1F_Text_JaciraDepois:
	.string "A IRACEMA, do ginásio aqui da\n"
	.string "cidade, treina Pokémon voadores.\p"
	.string "Antes de enfrentá-la, treine na\n"
	.string "ROTA 1 e na TRILHA DOS PÉS VIRADOS.$"


FolcloreScorza1F_Text_Cientista1:
	.string "Estudamos as lendas de Pindorama:\n"
	.string "o CURUPIRA, a IARA, o BOITATÁ...\p"
	.string "Toda lenda tem um fundo de verdade.$"

FolcloreScorza1F_Text_Cientista2:
	.string "A diretora, HELENA SCORZA, quase\n"
	.string "nunca aparece por aqui.\p"
	.string "Vive viajando atrás de lendas.$"

FolcloreScorza1F_Text_Recepcao:
	.string "Boas-vindas à SCORZA CORPORATION!\p"
	.string "Estagiários falam com a DRA. JACIRA,\n"
	.string "no meio do laboratório.$"

FolcloreScorza1F_Text_Maquina:
	.string "Uma máquina que mede a energia dos\n"
	.string "Pokémon. Os números não param\l"
	.string "de mudar...$"

FolcloreScorza1F_Text_Estante:
	.string "Relatório: “Pegadas invertidas\n"
	.string "vistas na TRILHA DOS PÉS VIRADOS.”$"
@ --- pós-jogo ---
FolcloreScorza1F_EventScript_Lendas::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, FolcloreScorza1F_EventScript_LendasAntes
	msgbox FolcloreScorza1F_Text_Lendas, MSGBOX_DEFAULT
	setvar VAR_0x8004, 15
	goto Folclore_EventScript_AltarLiberado

FolcloreScorza1F_EventScript_LendasAntes::
	msgbox FolcloreScorza1F_Text_LendasAntes, MSGBOX_DEFAULT
	release
	end

FolcloreScorza1F_Text_Lendas:
	.string "Campeão! Eu cuido do CADERNO\n"
	.string "DE LENDAS da SCORZA.\p"
	.string "Cada lugar de Pindorama tem\n"
	.string "uma pedra antiga onde as\l"
	.string "lendas aparecem.\p"
	.string "E a cada 25 espécies que você\n"
	.string "registrar, eu abro o caminho\l"
	.string "de uma ilha secreta. Vamos\l"
	.string "ver...$"

FolcloreScorza1F_Text_LendasAntes:
	.string "Estou montando o CADERNO DE\n"
	.string "LENDAS da SCORZA. Volte quando\l"
	.string "for campeão da LIGA!$"
