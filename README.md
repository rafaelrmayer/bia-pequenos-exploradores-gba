# Bia e os Pequenos Exploradores — GBA Edition 🦊🌸

> Para Bia, um pequeno universo. Para todos os outros, um convite à descoberta.

**Desenvolvido por Rafael Ricardo Mayer.**

Projeto independente de homebrew para Game Boy Advance (GBA), separado da [versão web](https://github.com/rafaelrmayer/bia-pequenos-exploradores.onrender.com).

## O que a v0.1 contém

- Primeira demonstração **nativa** para GBA, com resolução 240 × 160, usando o modo gráfico 3 (16 bits).
- Lume, raposinha de inspiração kitsune, desenhada com formas e cores próprias.
- Bosque das Cerejeiras com árvores rosadas, lua, chão e plataformas.
- Movimento horizontal, pulo duplo e pouso em plataformas.
- Sem inimigos, perdas de vidas, publicidade, cronômetro, login ou rede.

A v0.1 ainda **não** contém os outros nove ambientes, a girafinha, música, sistema de salvamento ou o acabamento visual do jogo web. Vamos introduzi-los gradualmente.

## Controles

| Botão | Ação |
|---|---|
| Direcional esquerdo/direito | Andar |
| A ou B | Pular / pulo duplo |
| Start | Voltar à posição inicial |

## Como obter uma ROM

1. Abra a aba **Actions** deste repositório.
2. Abra uma execução bem-sucedida de **Compilar ROM GBA**.
3. Baixe o artefato `Bia-Pequenos-Exploradores-GBA-v0.1`.
4. Extraia o ZIP para obter `bia-pequenos-exploradores.gba`.
5. Abra no emulador mGBA (PC) ou em um emulador GBA compatível no Android.

A compilação usa a imagem oficial `devkitpro/devkitarm` e o pacote `gba-dev`; o próprio GitHub Actions prepara o ambiente. O **build ainda precisa ser validado** na primeira execução.

Para compilar localmente, instale devkitARM com `gba-dev`, configure `DEVKITPRO` e `DEVKITARM` e execute `make`.

## Princípios

Este é um presente para Bia, compartilhado gratuitamente. O jogo não se conecta à internet, não coleta dados pessoais e não tem monetização. A versão GBA evolui de forma independente da versão para navegador.

## Status

Protótipo técnico **v0.1**. Código inicial não homologado em emuladores ou hardware real. Não inclui arquivos nem código proprietários da Nintendo.
