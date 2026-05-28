from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware
import paho.mqtt.publish as publish

app = FastAPI()

# libera acesso do HTML
app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

BROKER = " 192.168.0.34"
TOPICO = "PROJ/ECOSSISTEMA"

@app.post("/ligar")
def ligar_led():

    publish.single(
        TOPICO,
        "ON",
        hostname=BROKER,
        port=1883
    )

    return {"mensagem": "LED ligado"}

@app.post("/desligar")
def desligar_led():

    publish.single(
        TOPICO,
        "OFF",
        hostname=BROKER,
        port=1883
    )

    return {"mensagem": "LED desligado"}