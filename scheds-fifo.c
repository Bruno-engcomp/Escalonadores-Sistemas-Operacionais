#include<stdio.h>
#include<stdlib.h>
#include<time.h>

static int quantum = 2;

struct Processo {
   int proc; // id do processo, somente para identificacao
   int burst_time; // tempo necessario para CPU terminar a execucao do processo
   int remaining_time; // tempo que falta para um processo interrompido terminar
   int priorities; // numero de prioridade do processo
   int arrivalTime; // tempo de chegada de cada processo
   int wait_time; // tempo de espera do processo
   int tat; // Tempo total para um processo ser concluido, turn around time
};

// funcao para trocar processos de posicao
void swap(struct Processo *p1, struct Processo *p2) {
   struct Processo temp = *p1;
   *p1 = *p2;
   *p2 = temp;
}

// Function to find the waiting time for all processes
int waitingtime(struct Processo processo[], int n) {
   // waiting time for first process is 0
   int service_time[n];
   service_time[0] = processo [0].arrivalTime;
   processo[0].wait_time = 0;

   // calculating waiting time
   for (int i = 1; i < n ; i++ ) {
      // o tempo de serviço e o fim do processo anterior
      service_time[i] = service_time[i-1] + processo[i-1].burst_time;

      // Tempo de espera = tempo de serviço - tempo de chegada
      processo[i].wait_time = service_time[i] - processo[i-1].arrivalTime;

      // Se o resultado for negativo, o processo chegou após a CPU ficar livre
      if (processo[i].wait_time < 0)
         processo[i].wait_time = 0;

      // Ajuste do service_time se houve ociosidade da CPU
      // Antes o se um processo acabasse no segundo 5 e ficasse osioso, quando chegasse outro no 10, o codigo calcularia tempo de espera com 5, sendo que e 0
      if (service_time[i] < processo[i].arrivalTime)
         service_time[i] = processo[i].arrivalTime;
   }
   return 0;
}

// Function to calculate turn around time
int turnaroundtime(struct Processo processo[], int n) {
   // calculating turnaround time by adding
   // burst_time[i] + wait_time[i]
   int i;
   for (i = 0; i < n ; i++)
      processo[i].tat = processo[i].burst_time + processo[i].wait_time;
   return 0;
}

void generatePriorities(struct Processo processo[]) {
   for (int i = 0; i < 30 ; i++) { // Looping para atribuir valores aleatorios de prioridade
      processo[i].priorities = 1 + (rand() % 5);
   }
}

void generateProcessTime (struct Processo processo[]) {
   for (int i = 0; i < 30; i++) {
      processo[i].proc = i + 1;
   }
}

void generateBurstTime(struct Processo processo[]) {
   int choices[] = {5, 8, 12};
   int randomIndex;

   for (int i = 0; i < 30 ; i++) {
      randomIndex = rand() % 3;
      processo[i].burst_time = choices[randomIndex];
   }
}

void generateArrivalTime(struct Processo processo[]) {
   for (int i = 0; i < 30 ; i++) {
      processo[i].arrivalTime = 1 + (rand() % 45);
   }
}

void orderPriorityQueue(struct Processo processo[], int n) {
   for (int i = 0; i < n; i++) {
      for (int j = 0; j < n - i - 1; j++) {
         if (processo[j].priorities > processo[j + 1].priorities)
            swap(&processo[j], &processo[j+1]);
      }
   }
}

void orderByArrival(struct Processo processo[], int n) {
   for (int i = 0; i < n; i++) {
      for (int j = 0; j < n - i - 1; j++) {
         if (processo[j].arrivalTime > processo[j + 1].arrivalTime)
            swap(&processo[j], &processo[j+1]);
      }
   }
}

void displayStats(struct Processo processo[], int n) {
   printf("%-10s %-15s %-10s %-10s %-15s %-10s\n","Processes", "arrivalTime", "Burst", "Waiting", "Turn around", "priority");
   for (int i = 0; i < n; ++i) {
      printf("%-10d %-15d %-10d %-10d %-15d %-10d\n", processo[i].proc, processo[i].arrivalTime, processo[i].burst_time,
             processo[i].wait_time, processo[i].tat, processo[i].priorities);
   }
}

//Function to calculate average time
int avgtime(struct Processo processo[], int n) {
   int total_wt = 0, total_tat = 0;
   int i;
   //Function to find waiting time of all processes
   waitingtime(processo, n);
   //Function to find turn around time for all processes
   turnaroundtime(processo, n);
   //Display processes along with all details
   // Calculate total waiting time and total turn
   // around time
   for (i=0 ; i<n; i++) {
      total_wt += processo[i].wait_time;
      total_tat += processo[i].tat;
   }
   displayStats(processo, n);

   printf("Average waiting time = %.2f\n", (float)total_wt / (float)n);
   printf("Average turn around time = %.2f\n", (float)total_tat / (float)n);
   return 0;
}

void simulateSJF(struct Processo processo[], int n) {
   for (int i = 0; i < n; i++) {
      for (int j = 0; j < n - i - 1; j++) {
         if (processo[j].burst_time > processo[j + 1].burst_time)
            swap(&processo[j], &processo[j+1]);
      }
   }
   avgtime(processo, n);
}

void simulateSRTF(struct Processo processo[], int n) {
   int completados = 0, tempo_atual = 0, min_index, finishedWhen;
   int total_wt = 0, total_tat = 0;

   for (int i = 0; i < n; ++i) {
      processo[i].remaining_time = processo[i].burst_time; // Inicializa o remaining time atribuindo o burst time a cade processo
   }

   while (completados != n) {
      min_index = -1;
      int min_remaining = 10000; // valor deve ser bem alto para não ter chance de já ter um valor maior

      for (int i = 0; i < n; ++i) {
         if (processo[i].arrivalTime <= tempo_atual && processo[i].remaining_time > 0) {
            if (processo[i].remaining_time < min_remaining) {
               min_remaining = processo[i].remaining_time;
               min_index = i;
            }
         }
      }
      if (min_index != -1) {
         processo[min_index].remaining_time--;

         if (processo[min_index].remaining_time == 0)
         {
            completados++;
            finishedWhen = tempo_atual + 1;

            processo[min_index].tat = finishedWhen - processo[min_index].arrivalTime;

            processo[min_index].wait_time = processo[min_index].tat - processo[min_index].burst_time;

            if (processo[min_index].wait_time < 0)
               processo[min_index].wait_time = 0;

            total_wt += processo[min_index].wait_time;
            total_tat += processo[min_index].tat;
         }
      }
      tempo_atual++;
   }
   displayStats(processo, n);
   printf("Average waiting time = %.2f\n", (float)total_wt / (float)n);
   printf("Average turn around time = %.2f\n", (float)total_tat / (float)n);
}

void simulateRoundRobing(struct Processo processo[], int n) {
   int tempo_atual = 0, completos = 0;
   int total_wt = 0, total_tat = 0;

   for (int i = 0; i < n; ++i)
      processo[i].remaining_time = processo[i].burst_time; // Inicializa o remaining time atribuindo o burst time a cade processo

   while (completos < n) {
      int progresso = 0;

      for (int i = 0; i < n; ++i) {
         if (processo[i].arrivalTime <= tempo_atual && processo[i].remaining_time > 0) {
            progresso = 1;
            if (processo[i].remaining_time > quantum) {
               tempo_atual += quantum;
               processo[i].remaining_time -= quantum;
            }
            else {
               tempo_atual += processo[i].remaining_time;
               processo[i].wait_time = tempo_atual - processo[i].arrivalTime- processo[i].burst_time;
               processo[i].tat =tempo_atual - processo[i].arrivalTime;

               processo[i].remaining_time = 0;
               completos++;

               total_wt += processo[i].wait_time;
               total_tat += processo[i].tat;
            }
         }
      }
      if (!progresso) {
         tempo_atual++;
      }
   }
   displayStats(processo, n);
   printf("Average waiting time = %.2f\n", (float)total_wt / n);
   printf("Average turn around time = %.2f\n", (float)total_tat / n);
}

// main function
int main() {
   srand(time(NULL));
   //process id's
   struct Processo processo[30];
   generateProcessTime(processo);
   int n = sizeof processo / sizeof processo[0];
   //Burst time of all processes
   generateBurstTime(processo);

   generatePriorities(processo);

   generateArrivalTime(processo);

   orderByArrival(processo, n);

   printf("FIFO:\n");
   avgtime(processo, n);

   printf("\nSJF:\n");
   simulateSJF(processo, n);

   printf("\nSRTF\n");
   simulateSRTF(processo, n);


   printf("\nPriority FIFO:\n");
   orderPriorityQueue(processo, n);
   avgtime(processo, n);

   printf("\nRound Robing:\n");
   simulateRoundRobing(processo, n);

   return 0;
}