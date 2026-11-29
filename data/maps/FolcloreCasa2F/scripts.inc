@ Pokémon: Folclore — quarto do protagonista. O jogo começa aqui, de manhã:
@ o pai, Rodrigo, sobe a escada e acorda o jovem para o primeiro dia de estágio.

FolcloreCasa2F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FolcloreCasa2F_OnFrame
	.byte 0

FolcloreCasa2F_OnFrame:
	map_script_2 VAR_FOLCLORE_INTRO, 0, FolcloreCasa2F_EventScript_Intro
	map_script_2 VAR_FOLCLORE_INTRO, 2, FolcloreCasa2F_EventScript_Final
	.2byte 0

FolcloreCasa2F_EventScript_Intro::
	lockall
	delay 30
	playse SE_EXIT
	delay 20
	applymovement LOCALID_FOLCLORE_PAI_2F, FolcloreCasa2F_Movement_PaiVem
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, FolcloreCasa2F_EventScript_AcordaFilha
	msgbox FolcloreCasa2F_Text_AcordaFilho, MSGBOX_DEFAULT
	goto FolcloreCasa2F_EventScript_Tenis

FolcloreCasa2F_EventScript_AcordaFilha::
	msgbox FolcloreCasa2F_Text_AcordaFilha, MSGBOX_DEFAULT
FolcloreCasa2F_EventScript_Tenis::
	msgbox FolcloreCasa2F_Text_Presente, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FolcloreCasa2F_Text_RecebeuTenis
	waitfanfare
	waitmessage
	setflag FLAG_SYS_B_DASH
	msgbox FolcloreCasa2F_Text_ComoCorrer, MSGBOX_DEFAULT
	msgbox FolcloreCasa2F_Text_VaiPraScorza, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FOLCLORE_PAI_2F, FolcloreCasa2F_Movement_PaiVai
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_FOLCLORE_PAI_2F
	setflag FLAG_HIDE_FOLCLORE_PAI_2F
	setvar VAR_FOLCLORE_INTRO, 1
	releaseall
	end

FolcloreCasa2F_Movement_PaiVem:
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	step_end

FolcloreCasa2F_Movement_PaiVai:
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	step_end

FolcloreCasa2F_EventScript_Pai::
	msgbox FolcloreCasa2F_Text_VaiPraScorza, MSGBOX_NPC
	end

FolcloreCasa2F_EventScript_PC::
	msgbox FolcloreCasa2F_Text_PC, MSGBOX_SIGN
	end

FolcloreCasa2F_EventScript_TV::
	msgbox FolcloreCasa2F_Text_Videogame, MSGBOX_SIGN
	end

FolcloreCasa2F_Text_AcordaFilho:
	.string "PAI: {PLAYER}! Acorda, filho!\p"
	.string "Já são sete da manhã! Hoje é o seu\n"
	.string "primeiro dia de estágio na\l"
	.string "SCORZA CORPORATION, lembra?$"

FolcloreCasa2F_Text_AcordaFilha:
	.string "PAI: {PLAYER}! Acorda, filha!\p"
	.string "Já são sete da manhã! Hoje é o seu\n"
	.string "primeiro dia de estágio na\l"
	.string "SCORZA CORPORATION, lembra?$"

FolcloreCasa2F_Text_Presente:
	.string "PAI: Toma, comprei isto pra você.\n"
	.string "Pra não chegar atrasado logo\l"
	.string "no primeiro dia!$"

FolcloreCasa2F_Text_RecebeuTenis:
	.string "{PLAYER} recebeu os\n"
	.string "TÊNIS DE CORRIDA!$"

FolcloreCasa2F_Text_ComoCorrer:
	.string "{PLAYER} calçou os TÊNIS DE CORRIDA.\p"
	.string "Segure o botão B para correr.$"

FolcloreCasa2F_Text_VaiPraScorza:
	.string "PAI: A SCORZA fica na CIDADE IPÊ.\n"
	.string "É só seguir a ROTA 1, ao norte\l"
	.string "da vila.\p"
	.string "E nada de entrar no mato alto\n"
	.string "sem um Pokémon, hein?\p"
	.string "Vou descer e passar o café.$"

FolcloreCasa2F_Text_PC:
	.string "É o seu computador. O e-mail da\n"
	.string "SCORZA diz: “Estagiários, apresentem-se\l"
	.string "à DRA. JACIRA às oito horas.”$"

FolcloreCasa2F_Text_Videogame:
	.string "Um videogame. Hoje não dá tempo\n"
	.string "de jogar!$"

FolcloreCasa2F_EventScript_Final::
	lockall
	delay 30
	playse SE_EXIT
	delay 20
	applymovement LOCALID_FOLCLORE_PAI_2F, FolcloreCasa2F_Movement_PaiVem
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox FolcloreCasa2F_Text_Final, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FOLCLORE_PAI_2F, FolcloreCasa2F_Movement_PaiVai
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_FOLCLORE_PAI_2F
	setflag FLAG_HIDE_FOLCLORE_PAI_2F
	setvar VAR_FOLCLORE_INTRO, 3
	msgbox FolcloreCasa2F_Text_Fim, MSGBOX_DEFAULT
	releaseall
	end
FolcloreCasa2F_Text_Final:
	.string "Acorda! A SCORZA ligou!\p"
	.string "Disseram que querem te\n"
	.string "contratar. E não é mais como\l"
	.string "estagiário!\p"
	.string "...Campeão de Pindorama, hein?\n"
	.string "Eu sabia. O BOITATÁ também\l"
	.string "sabia.\p"
	.string "Desce, que o café está na\n"
	.string "mesa.$"
FolcloreCasa2F_Text_Fim:
	.string "FIM da história principal de\n"
	.string "POKÉMON: FOLCLORE.\p"
	.string "Obrigado por jogar! As lendas\n"
	.string "de Pindorama ainda esperam por\l"
	.string "você...$"
