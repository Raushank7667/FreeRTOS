#if CONFIG_FREERTOS_UNICORE
   satatic const BaseType_t app_cpu = 0;
#else 
   static const BaseType_t app_cpu = 1;
#endif

// Task: Perform some mundane task
void testTask(void *parameter){
  while(1){
    int a = 1;
    int b[100];

    //do something with array so it's not optimized out by the compiler
    for(int i=0; i<100; i++){
      b[i] =a+1;

    }
       Serial.println(b[0]);
       //Print out remaining stack memory (word)
       Serial.print("High water mark (word)");
       Serial.println(uxTaskGetStackHighWaterMark(NULL));

       //print out number of free heap memory bytes berofre malloc
       Serial.print("Heap before malloc (bytes): ");
       Serial.println(xPortGetFreeHeapSize());

       int *ptr =(int*) pvPortMalloc(1024* sizeof(int));

       //One way to prevent heap overflow is to check the malloc outpu
       if(ptr==NULL){
        Serial.println("Not enough memory");
       }
       else{
       //Do something with the memory so it's not optimized out by the compiler
       for(int i=0;i<1024;i++){
        ptr[i]=3;
       }
       }
       Serial.print("Heap after malloc (bytes): ");
       Serial.println(xPortGetFreeHeapSize());
       //free memory
       vPortFree(ptr);
       vTaskDelay(100/portTICK_PERIOD_MS);

  }
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  // Wait a moment to start (so we don't miss Serial output)
  vTaskDelay(1000/portTICK_PERIOD_MS);
  Serial.println();
  Serial.println("-------------------- FreeRTOS Memory Demo---------------------");

  //Start the only other task
  xTaskCreatePinnedToCore(testTask,
                          "Test Task",
                          1500,
                          NULL,
                          1,
                          NULL,
                          app_cpu);
  

  //Delete "setup and loop " task
  vTaskDelete(NULL);

}

void loop() {
  // put your main code here, to run repeatedly:

}
