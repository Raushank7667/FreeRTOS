
//Use only core 1 for demo purpose
#if CONFIG_FREERTOS_UNICORE
static const BaseType_t app_cpu =0;
#else
static const BaseType_t app_cpu=1;
#endif

//Pins
static const int led_pin = 2;

//Our Task:blink Led

void toggelLED(void * parameter){
        while(1){
          digitalWrite(led_pin,HIGH);
          vTaskDelay(500/portTICK_PERIOD_MS);
          digitalWrite(led_pin,LOW);
          vTaskDelay(500/portTICK_PERIOD_MS);
        }

}
void setup() {
  // put your setup code here, to run once:
  pinMode(led_pin,OUTPUT);
  //Task to run forever
  xTaskCreatePinnedToCore( // Use xTaskCreate() in vanilla FreeRTOS
                            toggelLED, //function to be called
                            "Toggle LED", //Name of the task
                            1024, // Stack size (bytes in ESP32, words in FreeRTOS)
                            NULL, // Parameter to pass to function
                            1, // task priority(0 to configMAX_PRIORITIES -1)
                            NULL, // tASK HANDLE
                            app_cpu //RUN ON ONE CORE FOR DEMO PURPOSE
            //IF this is vanila FreeRTOS , you'd wnat to call vTaskStartScheduler() in main after setting up your task



  );

}

void loop() {
  // put your main code here, to run repeatedly:

}
