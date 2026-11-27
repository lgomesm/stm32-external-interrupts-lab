# Laboratório STM32 — interrupções externas

Firmware em C para o **STM32F103C8T6** que demonstra interrupções EXTI, debounce e uma máquina de estados sem bloqueio. O projeto reúne os exercícios da prática 04 de Sistemas Microprocessados e inclui um roteiro de estudo, testes e apresentação.

> **Estado:** a lógica foi testada no computador. A compilação e vinculação completas para ARM, a gravação e a validação na placa ainda precisam ser realizadas. Os resultados de bancada abaixo são esperados, não medições já obtidas.

## Funcionalidades

| Entrada | Ação | Exercício |
| --- | --- | --- |
| A1 / PA1 | Alterna entre quatro distribuições dos tempos de D1–D4 | B.1 |
| A1, A2 e A3 | Filtragem independente de bordas durante 200 ms após a última borda aceita | B.2 |
| A2 / PA2 | Inverte a ordem da sequência na próxima troca de LED | B.3 |
| A3 / PA3 | Pausa a sequência, pisca os quatro LEDs seis vezes e retoma a fase anterior | B.4 |

Os LEDs D1, D2, D3 e D4 correspondem, respectivamente, a PB15, PB14, PB13 e PB12 e são **ativos em nível baixo**. Os botões usam pull-ups externos e interrupção na borda de descida. Na inicialização, cada turno tem estas durações: D1 600 ms ligado + 600 ms apagado; D2 240 + 240 ms; D3 120 + 120 ms; D4 60 + 60 ms.

No desafio B.4, esta implementação interpreta 80 ms como duração de cada fase: **80 ms ligado + 80 ms apagado**. A documentação explica a ambiguidade do enunciado e como alterar para 80 ms por ciclo completo, se necessário.

## Hardware e ferramentas

- STM32F103C8T6 com cristal HSE de 8 MHz e shield compatível com a pinagem acima.
- Programador ST-LINK, alimentação apropriada e conexões SWDIO, SWCLK, GND e referência de tensão conforme a placa.
- [STM32CubeIDE](https://www.st.com/content/st_com/en/stm32cubeide.html?tab=installer) e seu toolchain ARM; [STM32CubeMX](https://www.st.com/content/st_com/en/stm32cubemx.html) é opcional para conferir ou alterar o `.ioc`. A partir do CubeIDE 2.x, o CubeMX é instalado separadamente.
- Para executar somente os testes de lógica no computador, GCC ou Clang nativo com suporte a C11.

Confirme esquema, alimentação, polaridade e pull-ups antes de conectar. O projeto configura `GPIO_NOPULL` nos botões porque o shield do exercício possui resistores externos.

## Abrir, compilar e gravar

1. Clone o repositório:

   ```sh
   git clone https://github.com/lgomesm/stm32-external-interrupts-lab.git
   ```

2. Abra o STM32CubeIDE e importe **`Pratica_04/`**, que contém `.project`, `.cproject` e `Pratica_04.ioc`. Dependendo da versão, use **File > Import > General > Existing Projects into Workspace** ou **File > Import STM32 Project > STM32CubeMX/STM32CubeIDE**. Se já existir outro projeto com esse nome, use outro workspace.
3. Selecione o projeto e escolha **Project > Build Project**. Confira os erros no Console. O resultado esperado para a configuração Debug é `Debug/Pratica_04.elf`.
4. Conecte a placa e o ST-LINK, selecione **Debug As > STM32 Cortex-M C/C++ Application** e configure ST-LINK/SWD se solicitado. Após a gravação, use **Resume** se a execução parar em `main`.

A HAL, o CMSIS, o startup e o linker script recebidos com o projeto estão incluídos. Não é necessário regenerar o código para importá-lo. Após uma eventual regeneração pelo CubeMX, confira as configurações e os arquivos indicados no [guia completo](GUIA_DE_ESTUDO_E_APRESENTACAO.md#caso-precise-conferir-o-ioc).

## Demonstração dos exercícios

1. **Partida / B.1:** após reset, observe D1 → D2 → D3 → D4. Acione A1 e compare os tempos com a tabela do [guia](GUIA_DE_ESTUDO_E_APRESENTACAO.md#b1--sequência-e-rodízio); após quatro acionamentos aceitos, o modo volta ao inicial.
2. **B.2:** acione um botão uma vez e observe uma ação. O filtro temporal limita a aceitação do mesmo botão; testes por instrumento são necessários para verificar precisamente os 200 ms.
3. **B.3:** acione A2 e observe a inversão após a fase atual. Acione novamente para retornar ao sentido anterior.
4. **B.4:** acione A3 em uma fase ligada e depois em uma fase apagada. Confira seis piscadas sincronizadas e a retomada correspondente. Para contar ou medir os pulsos, use vídeo em câmera lenta ou instrumento.

O [roteiro detalhado de bancada](GUIA_DE_ESTUDO_E_APRESENTACAO.md#5-roteiro-de-testes-para-mostrar-ao-professor) traz procedimentos, comportamento esperado, limitações e explicações para apresentação.

## Testes automatizados

Na raiz do repositório, em Linux ou macOS:

```sh
gcc -std=c11 -Wall -Wextra -Werror -I Pratica_04/Core/Inc \
  testes/test_lab04.c Pratica_04/Core/Src/lab04.c -o /tmp/test_lab04
/tmp/test_lab04
```

No PowerShell do Windows, com GCC nativo no `PATH`:

```powershell
gcc -std=c11 -Wall -Wextra -Werror -I Pratica_04/Core/Inc testes/test_lab04.c Pratica_04/Core/Src/lab04.c -o testes/test_lab04.exe
.\testes\test_lab04.exe
```

Os testes cobrem os quatro modos, limites e independência do debounce, inversão, seis piscadas, retomada e estouro do contador de tempo. Eles não substituem a compilação para ARM nem os testes físicos. Um workflow de CI executa essa mesma verificação de lógica no GitHub Actions.

## Organização e aspectos técnicos

```text
Pratica_04/
  Core/Inc/lab04.h         Interface, estados e constantes da aplicação
  Core/Src/lab04.c         Máquina de estados e debounce independentes da HAL
  Core/Src/main.c          Configuração, callback e integração com GPIO
  Core/Src/stm32f1xx_it.c  Tratadores EXTI e SysTick
  Drivers/                 HAL e CMSIS fornecidos com o projeto
  Pratica_04.ioc           Configuração para STM32CubeMX
testes/test_lab04.c        Testes de lógica executáveis no computador
GUIA_DE_ESTUDO_E_APRESENTACAO.md
```

As ISRs delegam à HAL e registram eventos após o debounce. O superloop consome os eventos em uma seção crítica curta, atualiza a máquina de estados e escreve nos LEDs. O tempo é calculado por subtração sem sinal para suportar a volta do contador de 32 bits. Os detalhes e as escolhas sobre eventos simultâneos estão no [guia técnico](GUIA_DE_ESTUDO_E_APRESENTACAO.md#4-o-que-o-firmware-faz).

## Origem e licenças

O firmware foi adaptado do projeto e dos materiais de uma prática da disciplina de Sistemas Microprocessados. Componentes da STMicroelectronics e CMSIS mantêm seus avisos e arquivos de licença. Consulte [THIRD_PARTY.md](THIRD_PARTY.md) para a origem e as condições informadas nos arquivos recebidos. Nenhuma licença geral foi atribuída ao repositório.
