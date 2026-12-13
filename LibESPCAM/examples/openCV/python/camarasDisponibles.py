#!./venv/bin/python
# -*- coding: utf-8 -*-
################################################################################
#  Fco. Javier Rodriguez Navarro 
#  https://www.pinguytaz.net
#
#  camarasDisponibles.py: Obtenemos el número de camaras que tenemos disponibles en nuestro sistema
#
#  Historico:
#     - Junio 2025    V1: Creación 
#
# Previo:
#    python3 -m venv venv    Genera entorno
#    source venv/bin/activate        Activación del entorno Virtual
#    pip3 install -r requirements.txt     Instalación de dependencias en el entorno activado
################################################################################
import sys            # Para recoger los parámetros
import os
import cv2

def main(argv):
	max_camaras=5    # maximo numero de camaras a buscar.
	for i in range(max_camaras):
		cap = cv2.VideoCapture(i)  # Lo primero es intentar conectarse
		if cap.isOpened():    # Si se ha podido abrir es que existe.
			print("Disponible camara: ",i)
			cap.release()    # Se libera para intentar otra
		else:
			print("NO",i)
			#break

#############    Funciones

#############    Clases

############     Metodos



################# Lanzamiento de la funcion principal ##########################
if __name__ == "__main__":
    main(sys.argv)
