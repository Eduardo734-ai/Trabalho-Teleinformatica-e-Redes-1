# Simulador de Transmissão de Dados — TR1

Simulador de transmissão e recepção de dados desenvolvido em **C++17**, com interface gráfica em **GTK 3**, para a disciplina de **Teleinformática e Redes 1 (TR1)** da Universidade de Brasília (UnB).

O projeto simula a comunicação entre um transmissor e um receptor, passando pelas camadas de aplicação, enlace e física. Permite selecionar diferentes técnicas de enquadramento, detecção e correção de erros, codificação e modulação, além de simular a interferência de ruído gaussiano no canal de comunicação.

A interface apresenta a mensagem transmitida, a mensagem recebida e os gráficos do sinal antes e depois da aplicação do ruído.

## 1. Objetivo

O objetivo do projeto é implementar, de forma prática, os conceitos de transmissão digital de dados estudados em Teleinformática e Redes 1.

O simulador permite observar como uma mensagem textual é convertida em bits, preparada pela camada de enlace, transformada em um sinal pela camada física, transmitida por um canal sujeito a ruído e reconstruída pelo receptor.

Também permite analisar situações em que o ruído modifica os bits recebidos, verificando a atuação dos mecanismos de detecção e correção de erros.

O projeto foi desenvolvido com implementações próprias dos algoritmos de comunicação, sem utilizar bibliotecas externas para realizar as operações de CRC, Hamming, enquadramento ou modulação.

## 2. Funcionalidades

* Conversão de mensagens de texto em sequências de bits e reconstrução do texto recebido.
* Sete opções de codificação ou modulação.
* Quatro técnicas de enquadramento.
* Cinco métodos de detecção ou correção de erros, além da opção sem controle de erros.
* Simulação de um canal com ruído gaussiano aditivo (AWGN).
* Configuração da média e do desvio-padrão do ruído.
* Interface gráfica para configurar e executar transmissões.
* Visualização dos sinais original e recebido.
* Apresentação da mensagem recuperada e do resultado da transmissão.
* Tratamento de erros de recepção, preservando os gráficos da tentativa realizada.

## 3. Tecnologias utilizadas

| Tecnologia   | Finalidade                                  |
| ------------ | ------------------------------------------- |
| C++17        | Implementação do simulador e dos protocolos |
| GTK 3        | Interface gráfica                           |
| CMake        | Configuração e compilação                   |
| GCC/G++      | Compilação do código C++                    |
| Linux        | Ambiente de desenvolvimento e execução      |
| Git e GitHub | Versionamento do projeto                    |

A biblioteca padrão do C++ é utilizada para estruturas de dados, operações matemáticas, geração de números aleatórios e tratamento de exceções.

## 4. Arquitetura do simulador

O projeto foi organizado em módulos para separar as responsabilidades de cada camada e facilitar a manutenção do código.

### Camada de aplicação

Responsável pela conversão entre texto e bits.

No transmissor, a mensagem digitada pelo usuário é convertida em uma sequência binária. No receptor, os bits recuperados são convertidos novamente em texto.

### Camada de enlace

Responsável pelo enquadramento e pelos mecanismos de detecção e correção de erros.

Nessa camada são implementados os algoritmos que organizam os dados em quadros, acrescentam informações de controle e verificam a integridade dos dados recebidos.

### Camada física

Responsável pela representação dos bits como sinais.

Implementa os métodos de codificação de linha, modulação, demodulação e simulação de ruído no canal de comunicação.

### Transmissão

Coordena a execução das etapas do transmissor e do receptor.

Esse módulo integra as funções das diferentes camadas e preserva os sinais gerados mesmo quando uma falha impede a recuperação da mensagem.

### Interface gráfica

Permite configurar a transmissão, executar a simulação e visualizar os resultados.

A interface foi desenvolvida com GTK 3 para Linux, sem depender de uma interface de terminal durante a utilização do simulador.

## 5. Codificação e modulação

O simulador disponibiliza sete opções de representação do sinal.

### 5.1. NRZ-Polar

Representa cada bit por um nível de tensão:

* Bit `1`: nível positivo.
* Bit `0`: nível negativo.

Na recepção, o sinal é comparado com o nível zero para recuperar o bit transmitido.

### 5.2. Manchester

Cada bit é representado por duas metades de sinal, com uma transição no meio do intervalo.

A implementação utiliza:

* Bit `0`: nível negativo seguido de nível positivo.
* Bit `1`: nível positivo seguido de nível negativo.

A decodificação compara as duas amostras correspondentes a cada bit.

### 5.3. Bipolar

Utiliza três níveis de sinal.

O bit `0` é representado por tensão zero. Os bits `1` são representados alternadamente por níveis positivos e negativos.

A recepção utiliza um limiar para distinguir os pulsos dos níveis próximos de zero.

### 5.4. ASK — Amplitude Shift Keying

Utiliza a amplitude de uma portadora senoidal para representar os bits.

Na implementação:

* Bit `0`: ausência da portadora.
* Bit `1`: presença da portadora.

São utilizadas 20 amostras por bit. A demodulação emprega correlação com uma portadora de referência.

### 5.5. FSK — Frequency Shift Keying

Representa os bits por duas frequências diferentes de uma portadora senoidal.

Na implementação, são utilizadas frequências normalizadas distintas para os bits `0` e `1`, com 20 amostras por bit.

O receptor calcula a correlação do sinal com as duas frequências de referência para identificar o bit recebido.

### 5.6. 8PSK — 8-Phase Shift Keying

Agrupa os dados em símbolos de três bits, permitindo representar oito combinações diferentes.

Cada combinação é associada a uma fase da portadora.

A demodulação calcula as componentes em fase e em quadratura do sinal recebido e identifica o símbolo correspondente por correlação com as fases utilizadas pelo transmissor.

Quando necessário, o transmissor acrescenta bits de preenchimento para completar o último símbolo. Esses bits são retirados na recepção.

### 5.7. 32-QAM — Quadrature Amplitude Modulation

Agrupa os dados em símbolos de cinco bits, permitindo representar 32 combinações.

O projeto utiliza uma constelação própria de 32 pontos, distribuídos em três regiões:

* Quatro pontos internos.
* Doze pontos intermediários.
* Dezesseis pontos externos.

Cada símbolo é representado por componentes em fase (I) e em quadratura (Q).

Na recepção, as componentes são recuperadas por correlação, e o símbolo é identificado pela menor distância em relação aos pontos da constelação.

São utilizadas 20 amostras por símbolo. Assim como na 8PSK, bits de preenchimento são adicionados e posteriormente removidos quando necessário.

## 6. Técnicas de enquadramento

A camada de enlace disponibiliza quatro métodos de enquadramento.

### 6.1. Contagem de caracteres

Acrescenta um byte inicial que informa o tamanho total do quadro em bytes.

Na recepção, esse valor é utilizado para verificar se o quadro possui o tamanho esperado.

A implementação limita o quadro a 255 bytes, incluindo o byte de contagem.

### 6.2. Inserção de bytes

Utiliza bytes especiais para identificar o início e o fim do quadro.

Os valores utilizados são:

* `FLAG = 0x0F`
* `ESC = 0x1B`

Se um desses valores aparecer nos dados, o transmissor insere um byte de escape antes dele.

O receptor identifica e remove os escapes, recuperando a sequência original de dados.

### 6.3. Inserção de bits

Utiliza a sequência `01111110` para delimitar o quadro.

Para impedir que a mesma sequência apareça dentro dos dados, o transmissor insere automaticamente um bit `0` após cinco bits `1` consecutivos.

Na recepção, os bits inseridos são removidos e as flags são verificadas.

### 6.4. Entrelaçamento

Reorganiza a ordem dos bits para distribuir sua posição durante a transmissão.

A implementação organiza os dados em uma matriz de oito colunas e transmite os bits percorrendo as colunas.

Na recepção, a operação inversa reconstrói a ordem original dos bits.

O entrelaçamento é uma técnica de reorganização dos dados. Ele não detecta nem corrige erros sozinho, mas pode ser combinado com mecanismos de controle de erros.

## 7. Detecção e correção de erros

O simulador permite transmitir sem controle de erros ou selecionar um dos seguintes métodos.

### 7.1. Paridade par

Calcula a quantidade de bits `1` presentes nos dados e acrescenta um bit de paridade para que a quantidade total seja par.

O receptor verifica a paridade para identificar possíveis alterações na transmissão.

Esse método detecta erros que modificam uma quantidade ímpar de bits, mas não corrige os dados.

### 7.2. CRC-32

Implementa o algoritmo CRC-32 IEEE, utilizando o polinômio refletido `0xEDB88320`.

O transmissor calcula o CRC e acrescenta seus 32 bits aos dados.

Na recepção, o CRC é calculado novamente e comparado com o valor recebido. Se os valores forem diferentes, a transmissão é rejeitada.

O cálculo é implementado diretamente em C++, sem recorrer a bibliotecas externas de CRC.

### 7.3. Código de Hamming variável

O simulador implementa o código de Hamming de forma variável, adaptando a
quantidade de bits de paridade à quantidade de bits de dados que será
protegida.

Diferentemente de uma implementação fixa, como Hamming (7,4), o simulador
não divide obrigatoriamente os dados em grupos de quatro bits. A quantidade
de bits de dados é representada por `m`, e a quantidade necessária de bits
de paridade é representada por `r`.

A implementação determina `r` utilizando a condição:

\[
2^r \geq m + r + 1
\]

O menor valor de `r` que satisfaz essa condição é utilizado.

O tamanho final do código Hamming é:

\[
n = m + r
\]

Os bits de paridade são posicionados nas posições que são potências de 2:

\[
1,\ 2,\ 4,\ 8,\ 16,\ 32,\ldots
\]

As demais posições são utilizadas para armazenar os bits de dados.

Por exemplo, durante os testes do simulador foram obtidos os seguintes
valores:

| Bits de dados (`m`) | Bits de paridade (`r`) | Código resultante (`n`) |
|---:|---:|---:|
| 16 | 5 | 21 |
| 32 | 6 | 38 |
| 128 | 8 | 136 |

Na recepção, o simulador recalcula as verificações de paridade e monta a
síndrome do código Hamming. Caso a síndrome seja diferente de zero, seu
valor indica a posição do bit que sofreu alteração.

Se a posição indicada for válida, o receptor corrige o bit invertendo seu
valor:

- `0` passa para `1`;
- `1` passa para `0`.

Após a correção, os bits localizados nas posições de potência de 2 são
removidos e os bits de dados originais são recuperados.

A implementação foi validada também com a inserção proposital de um erro de
um bit. Durante o teste, o bit da posição 5 foi invertido antes da
decodificação. O receptor calculou a síndrome, identificou o erro e corrigiu
o bit, recuperando corretamente a mensagem transmitida.

O código de Hamming utilizado no projeto permite, portanto, corrigir um erro
de um bit dentro do bloco protegido. Ele não garante a correção correta de
múltiplos erros simultâneos.

### 7.4. Checksum

Utiliza um checksum de oito bits, calculado por soma em complemento de um.

O transmissor soma os bytes dos dados, tratando o transporte circular, e acrescenta o complemento do resultado.

O receptor refaz o cálculo para verificar a integridade da mensagem.

### 7.5. Paridade por colunas

Organiza logicamente os dados em linhas de oito bits.

Para cada uma das oito colunas, calcula um bit de paridade por meio de operações XOR.

Os oito bits de paridade são acrescentados aos dados e posteriormente verificados pelo receptor.

## 8. Canal de comunicação e ruído AWGN

O canal de comunicação permite simular a interferência de ruído gaussiano aditivo, conhecido como AWGN (*Additive White Gaussian Noise*).

O ruído é gerado utilizando os recursos de números aleatórios da biblioteca padrão do C++.

O usuário pode configurar:

* **Média:** valor médio do ruído adicionado ao sinal.
* **Desvio-padrão:** intensidade da dispersão dos valores de ruído.

O ruído é somado a cada amostra do sinal transmitido.

Quando a média e o desvio-padrão são iguais a zero, o canal não modifica o sinal.

Ao aumentar o desvio-padrão, é possível observar alterações no sinal recebido e avaliar o comportamento dos métodos de demodulação e controle de erros.

## 9. Fluxo de transmissão e recepção

O simulador integra os módulos em uma sequência completa.

**Transmissor**

1. Recebe a mensagem digitada na interface.
2. Converte o texto em bits.
3. Aplica os mecanismos de controle de erros que precedem o enquadramento.
4. Realiza o enquadramento selecionado.
5. Aplica paridade par ou Hamming, quando selecionados.
6. Acrescenta os bits de preenchimento necessários para 8PSK ou 32-QAM.
7. Executa a codificação ou modulação escolhida.
8. Envia o sinal ao canal de comunicação.

**Canal**

O sinal recebe a interferência do ruído AWGN configurado pelo usuário.

**Receptor**

1. Recebe o sinal com ruído.
2. Executa a decodificação ou demodulação.
3. Remove os bits de preenchimento, quando utilizados.
4. Verifica a paridade par ou realiza a correção Hamming, quando selecionadas.
5. Executa o desenquadramento.
6. Verifica os demais mecanismos de controle de erros, quando utilizados.
7. Converte os bits recuperados em texto.
8. Apresenta o resultado na interface gráfica.

Essa organização permite combinar as técnicas implementadas e acompanhar o comportamento da transmissão em diferentes condições.

## 10. Interface gráfica

A interface foi desenvolvida com GTK 3 e reúne os controles necessários para configurar a simulação.

O usuário pode:

* Digitar a mensagem que deseja transmitir.
* Selecionar o método de enquadramento.
* Selecionar o mecanismo de controle de erros.
* Selecionar a codificação ou modulação.
* Configurar a média e o desvio-padrão do ruído (aceita vírgula ou ponto como separador decimal, por exemplo `0,5` ou `0.5`).
* Executar a transmissão.
* Visualizar a mensagem recebida.
* Comparar graficamente o sinal original com o sinal após o ruído.

Quando ocorre uma falha na recepção, o simulador apresenta a mensagem de erro correspondente e preserva os sinais da tentativa, permitindo observar o resultado da transmissão mesmo quando os dados não podem ser recuperados corretamente.

Os sinais banda-base (NRZ-Polar, Manchester e Bipolar) são desenhados em degraus, mantendo o nível de tensão durante todo o intervalo de cada amostra. Os sinais com portadora são desenhados como curvas contínuas. A escala vertical dos gráficos é indicada em volts.

Se o ruído corromper a mensagem a ponto de gerar caracteres de controle ou bytes que não formam texto válido, esses caracteres aparecem como `�` na mensagem recebida.

## 11. Estrutura do projeto

```text
Trabalho-Teleinformatica-e-Redes-1/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── include/
│   ├── Aplicacao.hpp
│   ├── CamadaEnlace.hpp
│   ├── CamadaFisica.hpp
│   ├── InterfaceGUI.hpp
│   └── Transmissao.hpp
└── src/
    ├── Aplicacao.cpp
    ├── CamadaEnlace.cpp
    ├── CamadaFisica.cpp
    ├── InterfaceGUI.cpp
    ├── Simulador.cpp
    └── Transmissao.cpp
```

Os arquivos `.hpp` contêm as declarações das funções e estruturas utilizadas no projeto. Os arquivos `.cpp` contêm suas implementações.

O arquivo `Simulador.cpp` contém a rotina principal, enquanto `Transmissao.cpp` coordena as etapas de transmissão e recepção.

## 12. Requisitos para execução

O projeto foi desenvolvido para Linux e utiliza as seguintes dependências:

* Compilador compatível com C++17.
* CMake 3.16 ou superior.
* GTK 3 e seus arquivos de desenvolvimento.
* `pkg-config`.

Em sistemas Ubuntu ou derivados, as dependências podem ser instaladas com:

```bash
sudo apt update
sudo apt install build-essential cmake pkg-config libgtk-3-dev
```

## 13. Como compilar e executar

Clone o repositório:

```bash
git clone https://github.com/Eduardo734-ai/Trabalho-Teleinformatica-e-Redes-1.git
```

Entre na pasta do projeto:

```bash
cd Trabalho-Teleinformatica-e-Redes-1
```

Configure a compilação com CMake:

```bash
cmake -S . -B build
```

Compile o simulador:

```bash
cmake --build build
```

Execute o programa:

```bash
./build/simulador
```

Após a compilação, o executável `simulador` estará disponível na pasta `build`.

## 14. Exemplo de utilização

Uma configuração simples para verificar o funcionamento do simulador é:

| Parâmetro         | Valor                  |
| ----------------- | ---------------------- |
| Mensagem          | OLA                    |
| Modulação         | NRZ-Polar              |
| Enquadramento     | Contagem de caracteres |
| Controle de erros | Paridade par           |
| Média do ruído    | 0                      |
| Desvio-padrão     | 0                      |

Com essa configuração, a mensagem esperada na recepção é `OLA`, pois o canal não acrescenta interferência ao sinal.

Também foram realizadas transmissões com outras combinações de técnicas, incluindo Manchester com Hamming, FSK com CRC-32, 8PSK com checksum e 32-QAM com paridade por colunas.

Para observar o efeito do ruído, mantenha uma configuração e aumente gradualmente o desvio-padrão. Compare os gráficos e o resultado da recepção.

## 15. Tratamento de erros e limitações

O simulador implementa verificações para situações como:

* Quadros incompletos ou com tamanho inválido.
* Ausência de flags de enquadramento.
* Sequências de escape inválidas.
* Erros detectados por paridade, checksum ou CRC-32.
* Dados incompatíveis com as exigências de determinados algoritmos.
* Valores negativos para o desvio-padrão do ruído.

Algumas características do projeto devem ser consideradas:

* O simulador representa uma comunicação em software, sem transmissão por dispositivos físicos de rede.
* O transmissor e o receptor utilizam os mesmos parâmetros de modulação e referências de sinal.
* O tamanho do quadro é preservado internamente para permitir a remoção dos bits de preenchimento da 8PSK e da 32-QAM.
* O código de Hamming variável implementado corrige um erro de um bit no bloco protegido, mas não oferece correção garantida de múltiplos erros simultâneos.
* A paridade e o checksum possuem limitações próprias de detecção de erros.
* O entrelaçamento reorganiza os bits, mas não substitui um mecanismo de detecção ou correção.

## 16. Organização e desenvolvimento

O projeto foi estruturado de forma modular, separando a aplicação, a camada de enlace, a camada física, a transmissão e a interface gráfica.

Durante o desenvolvimento, foram implementados e verificados os algoritmos individualmente e, posteriormente, sua integração no fluxo completo de transmissão e recepção.

A versão final do projeto contém apenas os arquivos necessários à compilação e execução do simulador, sem os testes automatizados utilizados durante o desenvolvimento.

## 17. Contexto acadêmico

Este projeto foi desenvolvido como trabalho acadêmico da disciplina de **Teleinformática e Redes 1**, da **Universidade de Brasília (UnB)**.

Seu propósito é demonstrar, por meio de implementações próprias, o funcionamento de diferentes técnicas de transmissão de dados, enquadramento, modulação e controle de erros estudadas na disciplina.

## 18. Integrantes e contribuidores

O projeto é desenvolvido por um grupo de três integrantes.

| Integrante | Nome completo | E-mail | Perfil do GitHub |
| --- | --- | --- | --- |
| 1 | Carlos Eduardo de Oliveira Cardoso | carloseduardo220805@gmail.com | [@Eduardo734-ai](https://github.com/Eduardo734-ai) |
| 2 | Felipe Maximiano Cotrim | felipefeupudo@gmail.com| [@Felpera935](https://github.com/Felpera935) |
| 3 | Luiz Augusto de Holanda Azevedo | 241024277@aluno.unb.br | [@Luizholand4](https://github.com/luisholand4) |
