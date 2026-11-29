@ Pokémon: Folclore — Monte Brasa: dentro do vulcão. O Corpo-Seco acorda o Boitatá à força.

FolcloreMonteBrasa_MapScripts::
	.byte 0

FolcloreMonteBrasa_EventScript_Recruta1::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_2, FolcloreMonteBrasa_Text_Recruta1Intro, FolcloreMonteBrasa_Text_Recruta1Derrota
	msgbox FolcloreMonteBrasa_Text_Recruta1Depois, MSGBOX_AUTOCLOSE
	end

FolcloreMonteBrasa_Text_Recruta1Intro:
	.string "Calor nenhum segura o\n"
	.string "CORPO-SECO!$"

FolcloreMonteBrasa_Text_Recruta1Derrota:
	.string "Derreti...$"

FolcloreMonteBrasa_Text_Recruta1Depois:
	.string "O chefe ROQUE está lá em cima,\n"
	.string "perto da cratera.$"

FolcloreMonteBrasa_EventScript_Recruta2::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_3, FolcloreMonteBrasa_Text_Recruta2Intro, FolcloreMonteBrasa_Text_Recruta2Derrota
	msgbox FolcloreMonteBrasa_Text_Recruta2Depois, MSGBOX_AUTOCLOSE
	end

FolcloreMonteBrasa_Text_Recruta2Intro:
	.string "Mais um passo e você vira\n"
	.string "churrasco!$"

FolcloreMonteBrasa_Text_Recruta2Derrota:
	.string "Ai, queimou!$"

FolcloreMonteBrasa_Text_Recruta2Depois:
	.string "A máquina da usina está ligada\n"
	.string "no ninho do BOITATÁ!$"

FolcloreMonteBrasa_EventScript_Recruta3::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_4, FolcloreMonteBrasa_Text_Recruta3Intro, FolcloreMonteBrasa_Text_Recruta3Derrota
	msgbox FolcloreMonteBrasa_Text_Recruta3Depois, MSGBOX_AUTOCLOSE
	end

FolcloreMonteBrasa_Text_Recruta3Intro:
	.string "Você de novo? Some daqui!$"

FolcloreMonteBrasa_Text_Recruta3Derrota:
	.string "Sumi eu...$"

FolcloreMonteBrasa_Text_Recruta3Depois:
	.string "O DOUTOR VAZ vai ficar\n"
	.string "furioso.$"

FolcloreMonteBrasa_EventScript_Roque::
	trainerbattle_single TRAINER_TABITHA_MT_CHIMNEY, FolcloreMonteBrasa_Text_RoqueIntro, FolcloreMonteBrasa_Text_RoqueDerrota
	msgbox FolcloreMonteBrasa_Text_RoqueDepois, MSGBOX_AUTOCLOSE
	end

FolcloreMonteBrasa_Text_RoqueIntro:
	.string "ROQUE: A máquina já está\n"
	.string "acordando a serpente. Quando\l"
	.string "ela sair, vai pra dentro da\l"
	.string "nossa jaula!\p"
	.string "Você não vai atrapalhar!$"

FolcloreMonteBrasa_Text_RoqueDerrota:
	.string "Não acredito...$"

FolcloreMonteBrasa_Text_RoqueDepois:
	.string "ROQUE: Tarde demais. O BOITATÁ\n"
	.string "acordou furioso!$"

FolcloreMonteBrasa_EventScript_Boitata::
	lock
	faceplayer
	goto_if_not_defeated TRAINER_TABITHA_MT_CHIMNEY, FolcloreMonteBrasa_EventScript_BoitataPreso
	msgbox FolcloreMonteBrasa_Text_BoitataAcorda, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_MOLTRES, 45
	playmoncry SPECIES_MOLTRES, CRY_MODE_ENCOUNTER
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_BOITATA
	removeobject LOCALID_FOLCLORE_ROQUE
	setflag FLAG_FOLCLORE_BOITATA_OK
	addvar VAR_FOLCLORE_PROGRESS, 1
	fadescreen FADE_FROM_BLACK
	msgbox FolcloreMonteBrasa_Text_BoitataDepois, MSGBOX_DEFAULT
	release
	end

FolcloreMonteBrasa_EventScript_BoitataPreso::
	msgbox FolcloreMonteBrasa_Text_BoitataPreso, MSGBOX_DEFAULT
	release
	end

FolcloreMonteBrasa_Text_BoitataPreso:
	.string "Uma serpente de fogo se debate\n"
	.string "presa nos cabos da máquina...\l"
	.string "O homem ao lado não deixa\l"
	.string "ninguém chegar perto.$"

FolcloreMonteBrasa_Text_BoitataAcorda:
	.string "O BOITATÁ está solto e\n"
	.string "furioso! Os olhos de fogo\l"
	.string "encaram você...\p"
	.string "É preciso acalmar a serpente!$"

FolcloreMonteBrasa_Text_BoitataDepois:
	.string "O vulcão ficou em silêncio. A\n"
	.string "fumaça baixou.\p"
	.string "O CORPO-SECO fugiu e a cratera\n"
	.string "voltou a ficar calma.$"
