Smart Office Monitor – Futuros Ambientes de Trabalho com IoT

integrantes:
Victor Oliveira Alves - 565723
Joao Guilherme Guida - 565244

Projeto Global Solutions 2025 – Edge Computing & Computer Systems

Microcontrolador: ESP32
Comunicação: HTTP (ThingSpeak)
Sensores: DHT22 (temperatura/umidade), HC-SR04 (distância/ergonomia), Potenciômetro (biometria)
Atuadores: LED e Buzzer

1. Problema

Ambientes de trabalho modernos estão cada vez mais digitais — porém, ainda carregam problemas clássicos:
• Postura inadequada diante do computador
• Ambiente quente ou pouco ventilado
• Estresse e falta de pausas inteligentes
• Dificuldade de monitoramento contínuo sem depender de pessoas

Tudo isso reduz produtividade, aumenta fadiga e afeta a saúde física e mental.
Hoje, empresas sofrem com absenteísmo, queda de performance e doenças ocupacionais que poderiam ser evitadas com monitoramento inteligente.

2. Solução Proposta – Smart Office Monitor

Este projeto implementa um sistema IoT com ESP32 que monitora, em tempo real, condições ambientais, ergonomia e sinais biométricos básicos, gerando alertas imediatos no local e enviando telemetria para a nuvem.

Ele simula um posto de trabalho inteligente no modelo "Futuro do Trabalho", capaz de:

# Monitorar Conforto Ambiental

DHT22 mede temperatura e umidade

Algoritmo identifica risco de desconforto térmico

# Avaliar Ergonomia da Postura

Sensor ultrassônico detecta distância do usuário

Aproximação excessiva → alerta sonoro

# Medir Esforço ou Estresse (simulado via potenciômetro)

Valores altos acionam LED de aviso

# Enviar dados para a Nuvem

Envio HTTP GET para ThingSpeak para análise, dashboards e histórico

# Alertas Inteligentes

Buzzer para riscos imediatos

LED para desconforto acumulado

A proposta ilustra como edge computing + IoT melhora bem-estar, reduz riscos e apoia ambientes híbridos e conectados.

4. Instruções de Uso
Requisitos

ESP32 DevKit V1 (simulado no Wokwi)

DHT22

HC-SR04

LED

Buzzer

Potenciômetro

Conexão Wi-Fi configurada no código

Conta e API Key do ThingSpeak

Como executar no Wokwi

Acesse o link do projeto:
https://wokwi.com/projects/448167388890692609

Clique em Start Simulation

Observe no terminal serial:

leituras de temperatura e umidade
distância capturada pelo ultrassom
valor do potenciômetro
respostas das requisições HTTP

Interaja:

aproxime o objeto do HC-SR04 → buzzer dispara

aumente o potenciômetro → LED acende
altere a temperatura/umidade virtualmente

5. Dependências do Projeto

Bibliotecas usadas no firmware:

#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>


Wokwi já contém todas essas dependências no ambiente virtual.

6. Comunicação HTTP (ThingSpeak)

A telemetria é enviada via HTTP GET, exemplo:

https://api.thingspeak.com/update?api_key=3E0PG1JHGSVC6MHF
&field1=temperatura
&field2=umidade
&field3=distancia
&field4=biometria


Por que HTTP?
É simples, direto e suficiente para dashboards de monitoramento.

A ideia: cada leitura vira uma mensagem assíncrona para a nuvem.
Mas para esta versão, usamos apenas HTTP.


1. Diagrama do Circuito no Wokwi

ESP32

DHT22 no pino 15

HC-SR04 nos pinos TRIG 5 / ECHO 18

Potenciômetro no ADC34

LED no GPIO 2

Buzzer no GPIO 4

2. Tela da Simulação Rodando

10. Comentários sobre o Código
Coleta

dht.readTemperature() e dht.readHumidity()

HC-SR04 calculado via pulso ultrassônico

Potenciômetro lido em ADC

Processamento

limites de ergonomia e estresse definidos no edge

decisões imediatas, sem depender da nuvem

Alertas

LED = aviso acumulado

Buzzer = risco imediato (postura ruim)

Envio para a Nuvem

HTTP GET a cada ciclo

Permite dashboards e histórico

11. Impacto no Futuro do Trabalho

Este projeto demonstra, na prática:

prevenção de doenças ocupacionais

análise contínua do bem-estar do profissional

automação de cuidados no ambiente de trabalho

integração com telemetria e dashboards para RH

base real para ambientes híbridos e corporativos inteligentes

Representa exatamente o que o tema da GS pede: tecnologia aplicada para melhorar o trabalho humano.
