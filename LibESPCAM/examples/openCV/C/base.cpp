/********************************************************************************
*  Fco. Javier Rodriguez Navarro 
*  https://www.pinguytaz.net
*
*  Programa visualización camara, con funciones similar al de camaraIP de python
*
*  Historico:
*     - Junio 2025    V1: Creación 
*     - Diciembre 2026 Se amplia para que de la funcinalidad de camar IP que daba python
********************************************************************************/
#include <opencv2/opencv.hpp>
#include <iostream>
#include <curl/curl.h>
#include <thread>

// Configuración del ESP32-CAM
#define URL_CAMARA "http://192.168.50.1:8081/stream"  // Cambia esto a la IP de tu ESP32-CAM
#define URL_COMANDOS "http://192.168.50.1:8080"  // Comandos a la camara
#define NOMBRE_VENTANA "ESP32CAM"

// Prototipo de funciones definidas abajo
void rotaImagen(cv::Mat& frame, int anguloRotacion) ;
size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp);

int main(int argc, char** argv) 
{
     // Variables para control
     int anguloRotacion = 0;   // Inicialmente a 0

     // Abrir cámara ESP32-CAM
     cv::VideoCapture cap(URL_CAMARA,cv::CAP_ANY);
     //cv::namedWindow(NOMBRE_VENTANA, cv::WINDOW_GUI_NORMAL | cv::WINDOW_AUTOSIZE);  // Sin Barra
     cv::namedWindow(NOMBRE_VENTANA, cv::WINDOW_AUTOSIZE);

    // Se da el menu de opciones disponibles
    std::cout << "Conectado a ESP32-CAM. Controles:" << std::endl;
    std::cout << "  ESC -> Salir" << std::endl;
    std::cout << "  r   -> Rotar 90° (se acumula)" << std::endl;
    std::cout << "  f   -> Encender/Apagar Flash" << std::endl;
    std::cout << std::endl;

    while (cap.isOpened())
    {
        cv::Mat frame;

        bool ret = cap.read(frame);  // Leer un frame
        if (!ret || frame.empty())
        {
            std::cerr << "Error: lectura Frame Reconectando." << std::endl;
            // Esperar un momento antes de reconectar
            std::this_thread::sleep_for(std::chrono::seconds(2));

            // Intento de reconexión
            cap.release();
            cap.open(URL_CAMARA);   
            if (!cap.isOpened()) { std::cerr << "Error: No se pudo reconectar. Verifica la IP y el puerto." << std::endl; break; }
            std::cout << "Reconexión exitosa." << std::endl;
        }

        // Aplica rotación al frame
        rotaImagen(frame, anguloRotacion);

        // Mostramos en pantalla
        cv::imshow(NOMBRE_VENTANA, frame);

        // Control de teclado
        char tecla = (char) cv::waitKey(30);
        if (tecla == 27) // ESC Salir
        {
            std::cout << "Saliendo..." << std::endl;
            break;
        }
        else if (tecla == 'r' || tecla == 'R') 
        { 
            anguloRotacion += 45; std::cout << "Rotado " << anguloRotacion << "°" << std::endl; 
            if(anguloRotacion >= 360) anguloRotacion=0;
        }
        else if (tecla == 'f' || tecla == 'F') 
        { 
             CURL *curl;
             CURLcode res;
             char url[256];

             char respuesta[4096] ; // Buffer para la respuesta
             long http_code = 0;
             snprintf(url, sizeof(url), "%s/flash",URL_COMANDOS);
             // Inicia librería y crea una sesión
             curl_global_init(CURL_GLOBAL_DEFAULT);
             curl = curl_easy_init();
             if(curl)
             {
                curl_easy_setopt(curl, CURLOPT_URL, url);    // Indicamos URL
                // Permite que la respuesta se vaya almacenando en la variable respuesta
                curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);   // Definimos funcion callBack que recoge respuesta
                curl_easy_setopt(curl, CURLOPT_WRITEDATA, respuesta);           // Define donde almacenar datos

                // Realizar la petición GET
                res = curl_easy_perform(curl);
                curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);   // Codigo respuesta HTTP

                // Comprobar errores
                if(res != CURLE_OK) fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
                else    // Todo correcto se gestiona codigo y retorno.
                {
                   printf("Código HTTP: %ld\n", http_code);
                   printf("Respuesta: %s\n", respuesta);
                }

                curl_easy_cleanup(curl);
             } // If del Curl
             curl_global_cleanup();
        } // If comando Flash
    }

    // Limpiamos recursos
    cap.release();
    cv::destroyAllWindows();
    std::cout << "Programa finalizado." << std::endl;


    return 0;
}

/*
 *   Funcion para rotar, en cualquier angulo y no cv_rotate() qye solo tiene 90, 180, 270
*/
void rotaImagen(cv::Mat& frame, int anguloRotacion) 
{
    cv::Point2f center(frame.cols / 2.0, frame.rows / 2.0);
    cv::Mat rotMatrix = cv::getRotationMatrix2D(center, anguloRotacion, 1.0);
    cv::warpAffine(frame, frame, rotMatrix, frame.size());
}

// Callback para almacenar la respuesta en un buffer CURL
size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp)
{
    size_t total_size = size * nmemb;   // Calcula el tamaño de la respuesta
    //printf("Contenido completo de la respuesta\n %s\n",contents);

    memcpy(userp, contents, total_size);   // Copia solo respuesta
    return total_size;
}
