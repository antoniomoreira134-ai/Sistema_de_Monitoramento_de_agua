# Sistema de Monitoramento do Nível de Água em Reservatórios

## Parte 2 — Produto Final

Sistema embarcado desenvolvido na disciplina de Sistemas Embarcados, utilizando Arduino Uno para monitorar o nível e estimar o volume de água em reservatórios.

## Funcionalidades

- Monitoramento automático do nível de água.
- Exibição do volume estimado em mL no LCD.
- Sinalização por LEDs.
- Alerta sonoro para nível baixo e falhas.
- Filtro de mediana para redução de ruídos.
- Calibração pelo Monitor Serial.
- Temporização não bloqueante.

## Componentes utilizados

- Arduino Uno R3
- Sensor ultrassônico HC-SR04
- Display LCD 16x2 I2C
- LEDs verde, amarelo e vermelho
- Buzzer
- 3 resistores
- Protoboard
- Jumpers
- Recipiente plástico
- Suporte de fixação do sensor
- Cabo USB

## Mapeamento dos pinos

| Componente | Pino |
|---|---|
| HC-SR04 (TRIG) | D2 |
| HC-SR04 (ECHO) | D3 |
| Buzzer | D6 |
| LED verde | D8 |
| LED amarelo | D9 |
| LED vermelho | D10 |
| LCD (SDA) | A4 |
| LCD (SCL) | A5 |
| Alimentação do LCD e sensor | 5V |
| Retorno | GND |

## Configurações do produto

- Altura útil: 8 cm.
- Distância de referência: 14,21 cm.
- Capacidade configurada: 550 mL.
- Tolerância: 0,4 cm.
- Intervalo de medição: 1 segundo.
- Endereço I2C: 0x27.

## Como reproduzir o projeto

1. Instale a Arduino IDE.
2. Instale a biblioteca LiquidCrystal_I2C de Frank de Brabander. A biblioteca Wire já acompanha a plataforma Arduino.
3. Monte o circuito conforme o esquema elétrico e a tabela de pinos, com o Arduino desligado.
4. Utilize resistores em série com os LEDs.
5. Posicione o sensor acima do reservatório, utilizando o suporte.
6. Abra o arquivo Codigo_Final.ino na Arduino IDE.
7. Selecione a placa Arduino Uno e a porta correspondente.
8. Envie o código para a placa.
9. Mantenha os componentes eletrônicos secos.

## Estados de operação

| Estado | Nível | Sinalização |
|---|---|---|
| Alto | Acima de 50% | LED verde |
| Médio | 21% a 50% | LED amarelo |
| Baixo | 0% a 20% | LED vermelho e buzzer |
| Falha | Leitura inválida ou ausência de eco | LED vermelho e buzzer |

## Calibração

1. Mantenha o reservatório vazio.
2. Abra o Monitor Serial da Arduino IDE.
3. Envie o comando C.
4. Aguarde a atualização da distância de referência.

A calibração ajusta a referência durante a execução do sistema.

## Limitações

O volume apresentado é estimado proporcionalmente à altura da água. A precisão depende da geometria do reservatório e do posicionamento do sensor.

## Documentação

- Código-fonte atualizado.
- Esquema elétrico.
- Relatório final.
- Manual do usuário.
- Fotografia do protótipo físico.

## Referências

- [Biblioteca Wire](https://docs.arduino.cc/learn/communication/wire/)
- [Biblioteca LiquidCrystal I2C](https://github.com/fdebrabander/Arduino-LiquidCrystal-I2C-library)

Projeto desenvolvido para fins educacionais — 2026.
