#if CONFIG_FREERTOS_UNICORE
static const BaseType_t app_cpu = 0;
#else
static const BaseType_t app_cpu = 1;
#endif

// Some string to print
const char msg[] = "Barkadeer brig arr booty";

// Task handles
static TaskHandle_t task_1 = NULL;
static TaskHandle_t task_2 = NULL;

// ****************************************************************

// Task1 : Print message (lower priority)
void startTask1(void *parameter) {
  int msg_len = strlen(msg);

  while (1) {
    Serial.println();
    for (int i = 0; i < msg_len; i++) {
      Serial.print(msg[i]);
    }
    Serial.println();

    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

// Task2 : Print '*' (higher priority)
void startTask2(void *parameter) {
  while (1) {
    Serial.print('*');
    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

// ****************************************************************

void setup() {
  Serial.begin(300);
  delay(1000);

  Serial.println();
  Serial.println("----- FreeRTOS Task Demo -----");
  Serial.print("Running on core: ");
  Serial.println(xPortGetCoreID());
  Serial.print("Priority: ");
  Serial.println(uxTaskPriorityGet(NULL));

  // Create Task1 (lower priority)
  xTaskCreatePinnedToCore(
    startTask1,
    "Task 1",
    1024,
    NULL,
    1,
    &task_1,
    app_cpu
  );

  // Create Task2 (higher priority)
  xTaskCreatePinnedToCore(
    startTask2,
    "Task 2",
    1024,
    NULL,
    2,   // Higher priority
    &task_2,
    app_cpu
  );
}

void loop() {
  // Suspend/resume higher priority task
  for (int i = 0; i < 3; i++) {
    vTaskSuspend(task_2);
    vTaskDelay(2000 / portTICK_PERIOD_MS);

    vTaskResume(task_2);
    vTaskDelay(2000 / portTICK_PERIOD_MS);
  }

  // Delete Task1
  if (task_1 != NULL) {
    vTaskDelete(task_1);
    task_1 = NULL;
  }

 
}
