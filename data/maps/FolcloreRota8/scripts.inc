@ Pokémon: Folclore — Rota 8: serra com chuva; a Usina da Serra foi tomada pelo Corpo-Seco.

FolcloreRota8_MapScripts::
	.byte 0

FolcloreRota8_EventScript_Pescador::
	trainerbattle_single TRAINER_JARED, FolcloreRota8_Text_PescIntro, FolcloreRota8_Text_PescDerrota
	msgbox FolcloreRota8_Text_PescDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota8_EventScript_Lutador::
	trainerbattle_single TRAINER_JEFFREY_1, FolcloreRota8_Text_LutIntro, FolcloreRota8_Text_LutDerrota
	msgbox FolcloreRota8_Text_LutDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota8_EventScript_Tecnico::
	msgbox FolcloreRota8_Text_Tecnico, MSGBOX_NPC
	end

FolcloreRota8_EventScript_Bloqueio::
	msgbox FolcloreRota8_Text_Bloqueio, MSGBOX_NPC
	end

FolcloreRota8_EventScript_Placa::
	msgbox FolcloreRota8_Text_Placa, MSGBOX_SIGN
	end

FolcloreRota8_EventScript_PlacaUsina::
	msgbox FolcloreRota8_Text_PlacaUsina, MSGBOX_SIGN
	end

FolcloreRota8_Text_Placa:
	.string "ROTA 8 - SERRA DA CHUVA\n"
	.string "Sul: CIDADE TUPÃ$"

FolcloreRota8_Text_PlacaUsina:
	.string "USINA DA SERRA\n"
	.string "Energia para toda Pindorama.$"

FolcloreRota8_Text_Tecnico:
	.string "Socorro! O CORPO-SECO invadiu a\n"
	.string "usina!\p"
	.string "Eles ligaram uma máquina enorme\n"
	.string "no gerador e estão puxando toda\l"
	.string "a energia da serra!\p"
	.string "Você é da SCORZA, não é? Por\n"
	.string "favor, faça alguma coisa!$"

FolcloreRota8_Text_Bloqueio:
	.string "Ninguém passa! Ordem do chefe!\p"
	.string "Enquanto a máquina carrega, a\n"
	.string "estrada fica fechada.$"

FolcloreRota8_Text_PescIntro:
	.string "Com essa chuva o rio enche e os\n"
	.string "peixes sobem a serra!$"

FolcloreRota8_Text_PescDerrota:
	.string "Escapou do anzol...$"

FolcloreRota8_Text_PescDepois:
	.string "Desde que ligaram aquela usina,\n"
	.string "os raios caem mais aqui perto.$"

FolcloreRota8_Text_LutIntro:
	.string "Treino debaixo de chuva pra ficar\n"
	.string "mais forte! Hya!$"

FolcloreRota8_Text_LutDerrota:
	.string "Escorreguei na lama!$"

FolcloreRota8_Text_LutDepois:
	.string "Chuva não é desculpa pra perder.\n"
	.string "Mas foi o que aconteceu.$"
