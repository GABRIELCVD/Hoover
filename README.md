# Robô Hoover — Arduino + Raspberry Pi

Robô 4 rodas com Arduino Uno, sensor ultrassônico HC-SR04, barra seguidora de linha de 5 sensores, câmera Logitech 720p na cabeça com servo e Raspberry Pi 4 (1 GB) para streaming de vídeo e controle remoto.

## Hardware

- Chassi de MDF/madeira, 4 rodas com motores DC amarelos
- Arduino Uno
- HC-SR04 (ultrassônico) na cabeça, montado no servo
- Servo (cabeça pan-tilt) com a câmera Logitech 720p
- Barra seguidora de linha azul, 5 sensores, embaixo do chassi
- Ponte H L9110S (plaquinha azul com dois bornes verdes), 2 pinos por motor com PWM
- Raspberry Pi 4 (1 GB) em case azul impresso em 3D, ligado ao Arduino por USB
- Bateria principal: LiPo azul, carregada no carregador B3 (o diagrama com pilhas AA era genérico de kit)
- Alimentação do Pi: conversor buck 5 V / 3 A ligado na LiPo, ou power bank; Pi fica no corpo do robô, não na cabeça

## Mapeamento de pinos (Arduino Uno)

| Função | Pino |
|---|---|
| Motor A (A_1A / A_1B) | 5 / 6 |
| Motor B (B_1A / B_1B) | 3 / 11 |
| Servo da cabeça | 9 |
| TRIG / ECHO (HC-SR04) | 7 / 8 |
| Barra de linha (OUT1…OUT5) | A0 a A4 |
| Bumpers (para o GND) | 2 e 4 |

Só os pinos 3, 5, 6, 9, 10 e 11 têm PWM no Uno. A biblioteca `Servo` desativa o PWM dos pinos 9 e 10, por isso os motores usam 3, 5, 6 e 11.

## Objetivo

Fazer o Hoover seguir linha e desviar de obstáculos usando a câmera, de forma independente (autônoma):

- A câmera enxerga a linha e o Pi calcula para onde virar (visão computacional com OpenCV).
- A câmera também enxerga obstáculos à frente; o Pi desvia antes de bater.
- O Arduino continua cuidando dos motores e da segurança (bumpers e HC-SR04 como reserva).
- Arquitetura: Pi (visão) → comando `V <esq> <dir>` por USB → Arduino (motores).

## Arquivos

- `arduino/robo.ino` — desvio de obstáculo com PWM, bumper e varredura com servo
- `arduino/teste-barra-linha.ino` — teste da barra de linha, sem motores
- `arduino/seguidor-linha.ino` — seguidor de linha PD (Kp/Kd)
- `raspberry-pi/stream.py` — streaming MJPEG da câmera + controle por teclado (WASD/setas)

## Problemas conhecidos e soluções

1. **Não desvia de superfícies tortas**: o HC-SR04 perde o eco em parede inclinada e o `pulseIn` devolve 0, que o código antigo tratava como "caminho livre". Solução: bumpers com microswitch + varredura com o servo. Só software não resolve.
2. **Velocidade sem controle**: os motores estavam nos pinos 2 e 4, sem PWM. Remapeados para pinos com PWM.
3. **Pi reiniciando**: os motores derrubam a tensão na partida. Usar alimentação separada de 5 V / 3 A para o Pi (power bank ou buck dedicado). Todos os GNDs ligados entre si.

## Como usar

1. Abra `arduino/robo.ino` na Arduino IDE e faça o upload para o Uno.
2. Teste a barra com `arduino/teste-barra-linha.ino` e ajuste os trimpots até a leitura trocar de 0 para 1 sobre a fita preta.
3. No Pi, rode `python3 stream.py` e abra o endereço dele no navegador do PC.

## Licença

MIT
