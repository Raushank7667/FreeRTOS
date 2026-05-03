
// Use only one core for demo purpose
#if CONFIG_FREERTOS_UNICORE
    static const BaseType_t app_cpu = 0;
#else
    static const BaseType_t app_cpu = 1;
#endif

// Settings 
static const uint8_t msg_queue_len = 5;

//Global
static QueueHandle_t msg_queue;

// *******************************************************//
//Task

//Task : wait for item on queue and print it
void printMessage(void *paratmeters){
  int item;
  while(1){
 
  //see if there's a messgae in the queue (do not block)
  if(xQueueReceive(msg_queue, (void *)&item, 0) == pdTRUE){
    // Serial.println(item);
  }
  Serial.println(item);
  //Wait befor trying again
  vTaskDelay(300/portTICK_PERIOD_MS);
     
  }

}

void setup() {
  // put your setup code here, to run once:
   // put your setup code here, to run once:
  // Configure Serial
  Serial.begin(115200);

  // Wait a moment to start (so we don't miss Serial output)
  vTaskDelay(1000 / portTICK_PERIOD_MS);
  Serial.println();
  Serial.println("---FreeRTOS Heap Demo---");

  //cREATE QUEUE
  msg_queue = xQueueCreate(msg_queue_len, sizeof(int));

  //start print task
  xTaskCreatePinnedToCore(printMessage,
                          "Print Message",
                          1024,
                          NULL,
                          1,
                          NULL,
                          app_cpu);


}

void loop() {
  // put your main code here, to run repeatedly:
  static int num = 0;
  //Try to add item to que for 10 ticks , fail if queue is full
  if(xQueueSend(msg_queue, (void*)&num, 10) != pdTRUE){
    Serial.println("Queue is full");
  }
  num = num +1;
 vTaskDelay(500/portTICK_PERIOD_MS);
}
