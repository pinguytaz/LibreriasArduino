# instalar entorno sudo pacman -S opencv pkg-config cmake make git

# Base con comandos para uso como camara IP
g++ -std=c++17 base.cpp -o base.elf -I/usr/include/opencv5 -lopencv_core -lopencv_imgproc -lopencv_imgcodecs -lopencv_videoio -lopencv_highgui -lopencv_geometry -lcurl 

#Ejemplo de activación de Flash
g++ -std=c++17 flash.cpp -o flash.elf -I/usr/include/opencv5 -lopencv_core -lopencv_imgcodecs -lopencv_videoio -lopencv_highgui -lcurl

