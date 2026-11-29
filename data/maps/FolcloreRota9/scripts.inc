@ Pokémon: Folclore — Rota 9: vale com neblina, da serra até a Vila Candeia.

FolcloreRota9_MapScripts::
	.byte 0

FolcloreRota9_EventScript_Benzedeira::
	trainerbattle_single TRAINER_TIFFANY, FolcloreRota9_Text_BenzIntro, FolcloreRota9_Text_BenzDerrota
	msgbox FolcloreRota9_Text_BenzDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota9_EventScript_Andarilho::
	trainerbattle_single TRAINER_EDWARD, FolcloreRota9_Text_AndIntro, FolcloreRota9_Text_AndDerrota
	msgbox FolcloreRota9_Text_AndDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota9_EventScript_Viajante::
	trainerbattle_single TRAINER_ISAAC_1, FolcloreRota9_Text_ViaIntro, FolcloreRota9_Text_ViaDerrota
	msgbox FolcloreRota9_Text_ViaDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota9_EventScript_Velho::
	msgbox FolcloreRota9_Text_Velho, MSGBOX_NPC
	end

FolcloreRota9_EventScript_Placa::
	msgbox FolcloreRota9_Text_Placa, MSGBOX_SIGN
	end

FolcloreRota9_Text_Placa:
	.string "ROTA 9 - VALE DA NEBLINA\n"
	.string "Norte: VILA CANDEIA$"

FolcloreRota9_Text_Velho:
	.string "Nessa neblina a gente só enxerga\n"
	.string "quem já está do nosso lado.\p"
	.string "Na VILA CANDEIA, lá em cima, o povo\n"
	.string "acende vela pra espantar o que\l"
	.string "anda de noite.$"

FolcloreRota9_Text_BenzIntro:
	.string "Vem cá que eu te benzo... depois\n"
	.string "da batalha!$"

FolcloreRota9_Text_BenzDerrota:
	.string "Arruda nenhuma deu jeito!$"

FolcloreRota9_Text_BenzDepois:
	.string "A DONA LURDES é a benzedeira mais\n"
	.string "forte da vila.$"

FolcloreRota9_Text_AndIntro:
	.string "Me perdi na neblina. Pelo menos\n"
	.string "achei alguém pra lutar!$"

FolcloreRota9_Text_AndDerrota:
	.string "Perdido e derrotado...$"

FolcloreRota9_Text_AndDepois:
	.string "Siga a trilha clara que você não\n"
	.string "se perde.$"

FolcloreRota9_Text_ViaIntro:
	.string "Você também ouviu os passos na\n"
	.string "neblina?$"

FolcloreRota9_Text_ViaDerrota:
	.string "Eram os seus, pelo jeito.$"

FolcloreRota9_Text_ViaDepois:
	.string "A vila fica logo ali em cima.$"
