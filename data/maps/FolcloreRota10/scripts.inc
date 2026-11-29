@ Pokémon: Folclore — Rota 10: campo à noite e a ponte velha.
@ A Mula sem cabeça corre por aqui de noite. Na ponte acontece a 2ª viagem do Celebi:
@ o jogador vê o pai, jovem, salvando o Boitatá de caçadores.

FolcloreRota10_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreRota10_OnTransition
	.byte 0

FolcloreRota10_OnTransition:
	setflag FLAG_HIDE_FOLCLORE_PASSADO
	setflag FLAG_HIDE_FOLCLORE_MULA
	gettimeofday
	goto_if_eq VAR_RESULT, TIME_NIGHT, FolcloreRota10_EventScript_MostraMula
	end

FolcloreRota10_EventScript_MostraMula:
	clearflag FLAG_HIDE_FOLCLORE_MULA
	end

FolcloreRota10_EventScript_Nada::
	end

FolcloreRota10_EventScript_Mula::
	lock
	playmoncry SPECIES_RAPIDASH, CRY_MODE_ENCOUNTER
	msgbox FolcloreRota10_Text_Mula, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_MULA
	fadescreen FADE_FROM_BLACK
	msgbox FolcloreRota10_Text_MulaFoi, MSGBOX_DEFAULT
	release
	end

FolcloreRota10_EventScript_Celebi::
	lockall
	clearflag FLAG_HIDE_FOLCLORE_PASSADO
	addobject LOCALID_FOLCLORE_CELEBI_R10
	playmoncry SPECIES_CELEBI, CRY_MODE_NORMAL
	msgbox FolcloreRota10_Text_Brilho, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_FOLCLORE_CELEBI_R10
	addobject LOCALID_FOLCLORE_BOITATA_R10
	addobject LOCALID_FOLCLORE_CACADOR_1
	addobject LOCALID_FOLCLORE_CACADOR_2
	addobject LOCALID_FOLCLORE_PAI_JOVEM
	fadescreen FADE_FROM_WHITE
	msgbox FolcloreRota10_Text_Passado, MSGBOX_DEFAULT
	playmoncry SPECIES_MOLTRES, CRY_MODE_WEAK
	msgbox FolcloreRota10_Text_Cacadores, MSGBOX_DEFAULT
	waitmoncry
	msgbox FolcloreRota10_Text_PaiJovem, MSGBOX_DEFAULT
	msgbox FolcloreRota10_Text_CacadoresFogem, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FOLCLORE_CACADOR_1, FolcloreRota10_Movement_Foge
	applymovement LOCALID_FOLCLORE_CACADOR_2, FolcloreRota10_Movement_Foge
	waitmovement 0
	removeobject LOCALID_FOLCLORE_CACADOR_1
	removeobject LOCALID_FOLCLORE_CACADOR_2
	msgbox FolcloreRota10_Text_PaiSolta, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MOLTRES, CRY_MODE_NORMAL
	applymovement LOCALID_FOLCLORE_BOITATA_R10, FolcloreRota10_Movement_Voa
	waitmovement 0
	waitmoncry
	removeobject LOCALID_FOLCLORE_BOITATA_R10
	msgbox FolcloreRota10_Text_PaiFinal, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_FOLCLORE_PAI_JOVEM
	setflag FLAG_HIDE_FOLCLORE_PASSADO
	fadescreen FADE_FROM_WHITE
	msgbox FolcloreRota10_Text_Volta, MSGBOX_DEFAULT
	setvar VAR_FOLCLORE_CELEBI, 2
	addvar VAR_FOLCLORE_PROGRESS, 1
	releaseall
	end

FolcloreRota10_Movement_Foge:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

FolcloreRota10_Movement_Voa:
	jump_in_place_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

FolcloreRota10_EventScript_Vaqueiro::
	trainerbattle_single TRAINER_BRIDGET, FolcloreRota10_Text_VaqIntro, FolcloreRota10_Text_VaqDerrota
	msgbox FolcloreRota10_Text_VaqDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota10_EventScript_Roceira::
	trainerbattle_single TRAINER_JOHNSON, FolcloreRota10_Text_RocIntro, FolcloreRota10_Text_RocDerrota
	msgbox FolcloreRota10_Text_RocDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota10_EventScript_Placa::
	msgbox FolcloreRota10_Text_Placa, MSGBOX_SIGN
	end

FolcloreRota10_EventScript_PlacaPonte::
	msgbox FolcloreRota10_Text_PlacaPonte, MSGBOX_SIGN
	end

FolcloreRota10_Text_Placa:
	.string "ROTA 10 - CAMPO DA PONTE VELHA\n"
	.string "Sul: VILA CANDEIA$"

FolcloreRota10_Text_PlacaPonte:
	.string "PONTE VELHA\n"
	.string "Construída há mais de cem anos.$"

FolcloreRota10_Text_Mula:
	.string "Uma égua sem cabeça, soltando\n"
	.string "fogo pelo pescoço!\p"
	.string "É a MULA SEM CABEÇA!$"

FolcloreRota10_Text_MulaFoi:
	.string "Ela disparou campo afora e sumiu\n"
	.string "no escuro...\p"
	.string "Dizem que só um campeão consegue\n"
	.string "alcançá-la.$"

FolcloreRota10_Text_Brilho:
	.string "Um brilho verde surge no meio da\n"
	.string "ponte...\p"
	.string "É o mesmo brilho que te puxou pro\n"
	.string "passado na mata!$"

FolcloreRota10_Text_Passado:
	.string "A ponte parece nova. O céu está\n"
	.string "diferente.\p"
	.string "Parece que você voltou muitos\n"
	.string "anos no tempo...$"

FolcloreRota10_Text_Cacadores:
	.string "CAÇADOR: Encurralamos a serpente\n"
	.string "de fogo! Joga a rede!\p"
	.string "Com o BOITATÁ preso, a gente fica\n"
	.string "rico!$"

FolcloreRota10_Text_PaiJovem:
	.string "RAPAZ: Larguem ele!\p"
	.string "O BOITATÁ protege a mata do fogo\n"
	.string "dos homens. Se ele sumir, quem\l"
	.string "cuida dela?\p"
	.string "Vão ter que passar por mim\n"
	.string "primeiro!$"

FolcloreRota10_Text_CacadoresFogem:
	.string "CAÇADOR: O moleque é louco!\n"
	.string "Vamos embora!$"

FolcloreRota10_Text_PaiSolta:
	.string "RAPAZ: Vai, amigo. Ninguém vai te\n"
	.string "prender enquanto eu estiver\l"
	.string "aqui.$"

FolcloreRota10_Text_PaiFinal:
	.string "RAPAZ: Um dia ainda conto pro meu\n"
	.string "filho que eu vi o BOITATÁ de\l"
	.string "pertinho...\p"
	.string "Meu nome? RODRIGO. Por quê?$"

FolcloreRota10_Text_Volta:
	.string "O brilho verde some e a ponte\n"
	.string "volta a ser velha.\p"
	.string "Aquele rapaz... era o pai!\n"
	.string "Então era esse o segredo dele.$"

FolcloreRota10_Text_VaqIntro:
	.string "Tô tocando a boiada pra casa.\n"
	.string "Mas antes, uma batalha!$"

FolcloreRota10_Text_VaqDerrota:
	.string "Perdi a boiada e a batalha!$"

FolcloreRota10_Text_VaqDepois:
	.string "De noite eu não passo aqui nem a\n"
	.string "pau. A MULA anda solta!$"

FolcloreRota10_Text_RocIntro:
	.string "Colhi milho o dia inteiro. Agora\n"
	.string "quero diversão!$"

FolcloreRota10_Text_RocDerrota:
	.string "Fiquei sem milho e sem vitória.$"

FolcloreRota10_Text_RocDepois:
	.string "Na ponte velha acontecem coisas\n"
	.string "estranhas. Brilhos, vozes...$"
