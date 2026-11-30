@ Pokémon: Folclore — Caverna do Mapinguari: o gigante da mata bloqueia a passagem para a Cidade Jaci.

FolcloreCavernaMapinguari_MapScripts::
	.byte 0

FolcloreCavernaMapinguari_EventScript_Trilheiro::
	trainerbattle_single TRAINER_FELIX, FolcloreCavernaMapinguari_Text_TrilheiroIntro, FolcloreCavernaMapinguari_Text_TrilheiroDerrota
	msgbox FolcloreCavernaMapinguari_Text_TrilheiroDepois, MSGBOX_AUTOCLOSE
	end

FolcloreCavernaMapinguari_Text_TrilheiroIntro:
	.string "Você ouviu esse ronco? Não fui\n"
	.string "eu!$"

FolcloreCavernaMapinguari_Text_TrilheiroDerrota:
	.string "Foi meu Pokémon...$"

FolcloreCavernaMapinguari_Text_TrilheiroDepois:
	.string "O ronco vem do fundo da\n"
	.string "caverna.$"

FolcloreCavernaMapinguari_EventScript_Espeleologa::
	trainerbattle_single TRAINER_VIOLET, FolcloreCavernaMapinguari_Text_EspeleologaIntro, FolcloreCavernaMapinguari_Text_EspeleologaDerrota
	msgbox FolcloreCavernaMapinguari_Text_EspeleologaDepois, MSGBOX_AUTOCLOSE
	end

FolcloreCavernaMapinguari_Text_EspeleologaIntro:
	.string "Mapeio cada canto desta\n"
	.string "caverna!$"

FolcloreCavernaMapinguari_Text_EspeleologaDerrota:
	.string "Me perdi no mapa.$"

FolcloreCavernaMapinguari_Text_EspeleologaDepois:
	.string "Tem pegadas gigantes perto da\n"
	.string "saída leste.$"

FolcloreCavernaMapinguari_EventScript_Bloqueio::
	goto_if_set FLAG_FOLCLORE_MAPINGUARI_OK, FolcloreCavernaMapinguari_EventScript_Fim
	lockall
	playmoncry SPECIES_URSALUNA, CRY_MODE_ENCOUNTER
	msgbox FolcloreCavernaMapinguari_Text_Ronco, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_URSALUNA, 87
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_MAPINGUARI
	setflag FLAG_FOLCLORE_MAPINGUARI_OK
	addvar VAR_FOLCLORE_PROGRESS, 1
	fadescreen FADE_FROM_BLACK
	msgbox FolcloreCavernaMapinguari_Text_Passou, MSGBOX_DEFAULT
	releaseall
FolcloreCavernaMapinguari_EventScript_Fim::
	end

FolcloreCavernaMapinguari_EventScript_Mapinguari::
	lock
	call FolcloreCavernaMapinguari_EventScript_Bloqueio
	release
	end

FolcloreCavernaMapinguari_Text_Ronco:
	.string "Um ronco enorme faz a caverna\n"
	.string "tremer...\p"
	.string "O MAPINGUARI se levanta e\n"
	.string "fecha a passagem!$"

FolcloreCavernaMapinguari_Text_Passou:
	.string "O gigante da mata voltou pra\n"
	.string "escuridão. O caminho está\l"
	.string "livre!$"
