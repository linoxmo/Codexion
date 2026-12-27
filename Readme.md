*This activity has been created as part of the 42 curriculum by tmagoudi*

# Description:

In this Subject, we will manipulate the library pthread in c to understand the Basics of threads. 
We will work with coders. Each coder has to perform 3 actions, wich are compiling, debugging, and refactoring. To start compiling, each coders has to connect to two dongles. One on his left, and one on is right. In the subject, there is one dongle for one coder. So not all coders are compiling at the same time. If a coders stops coding during a certain time, he will burnout, wich finished the programm. When a coder finishes compiling, they put both dongles back on the table and start
debugging. Once debugging is done, they start refactoring. The simulation stops when a coder burns
out due to lack of compiling.
Each coders is a thread, each dongles are ordered. They must be no bug in the code.
A separate monitor thread must detect burnout precisely and stop the simulation. The burnout log must be printed within 10 ms of the actual burnout time.

# Instructions:

The input of the code should be the compiled file ./codexion with the following parameters : number_of_coders, time_to_burnout, time_to_compile, time_to_debug, time_to_refactor, number_of_compiles_required, dongle_cooldown, scheduler.

Clone the project. When it's done, run make to compiles all the files. Make clean to clean the projet. 

Make debug compile the code with the flag -g to use Valgrind.
Then : valgrind --track-origins=yes ./codexion_dbg 4 2000 100 100 100 3 50 fifo to check leeks


# Blocking Cases Handled:

## Explications

### Deadlock and Coffman Conditions: 
Deadlock is a definitif thread blocage. For example, THreads are waiting each other beccause they cant continue without the other. Coffman show there are 4 conditions that has to be reunited to have a deadlock: \
Mutuelle exclusion : a ressource can be use by one thread only (like the dongle)\
Hold and wait : A thread waits a ressource while waiting for an other\
No preemption: You cant take awy a ressource from a dongle tha has it
Waiting in roud : A wait B waits c Wait A.\
To stop any risk of deadlock , you should destroy one of this conditions. \

Here we lock always in the same order the dongles. From the most little to the biggest. So if A B C, wants dongles: \

A will take 1 than 2 \
B will take 2 than 3 \
C will take 1 than 3\
But 1 is taken , C will not take 3 and B can take 2 and 3 and start compiling.

### Starvation : 

A thread never received his ressources to work.\
To stop this, we have a queue per dongle.\
When two coders are waiting for a dongle, how do we choose who received it first ?\
We are working with to way of synchronizing Threads, wich are FIFO(First In, First Out) and EDF (Earliest Deadline First):

FIFO serve the coder in the order of arrival. First to ask, first to get serve. It doesnt care about urgency.
EDF looks the coder who noeeds the most to code and give it a dongle, it's more efficient but less faire.

### Cooldown Gestion:

After beeing used, a dongle is not available during dongle_cooldown ms. \
We have to memorised when it will be reusable.\
So there is this variable.\
```c
d->in_use = 0;
d->available_at = get_time_ms() + c->sh->arguments.dongle_cooldown;
pthread_cond_broadcast(&d->cond);
```
When the resource is acquired, the coder compares `get_time_ms()` to `available_at`.\
If it is too early, it sleeps using `pthread_cond_timedwait` in 1-ms increments, under the dongle's mutex, so that the check and the wait are atomic. \
The broadcast upon release wakes up the waiting neighbors. \
This lead an imprecision of 1 ms, wich is lower as the subject tolerate it:

### Precise burnout detection:

When the burnout is produce we have to detec it fast. It's done in the monitor.
The monitor is running in paralle of the threads. \
Every coder as alst_compile int the begining of the code. Every ms, the monitor is\
looking all the coders, he is reading lst_compile and comparing it to\
get_time_ms() - last > time_to_burnout. \
It's precision is 1 ms, which is lower than th eprecision of the subject. \

### Logs serialisation

Logs should not write after burnouts, and multiples threads should not write together. A mutex dedicated to show has been created.

## Tests

### Parsing Tests: 

The Error Message should be suitable: \ 
./codexion \
./codexion 4 800 100 100 100 3 50 \
./codexion 4 800 100 100 100 3 50 fifo \
./codexion abc 800 100 100 100 3 50 fifo \
./codexion 4 -800 100 100 100 3 50 fifo \
./codexion 4 800 100 100 100 3 50 lifo \
./codexion 4 800 100 100 100 3 50 FIFO \
./codexion 4 8x0 100 100 100 3 50 fifo \
./codexion 99999999999 800 100 100 100 3 50 fifo \
./codexion 0 800 100 100 100 3 50 fifo

### Basic Tests
./codexion 4 800 100 100 100 3 50 fifo should work. \
./codexion 1 800 100 100 100 3 50 fifo should burn out \
./codexion 5 300 200 200 200 3 0 fifo should burn out 

### No Error Tests
This tests verifies that th programm is working well. \
The programm finished alone without burned out. \
Every coder should compil only 3 times. \
Timestamps begin near 0 and always went up. \
Never 2 neighbour should compile together. \
Never two codrs compile together.\
./codexion 4 2000 100 100 100 3 50 fifo \
./codexion 4 2000 100 100 100 3 50 edf \
./codexion 2 2000 100 100 100 3 50 fifo \
./codexion 5 2000 100 100 100 3 0 edf 


### Limits : 
The first two cases test with 1 coders, plus the timestamp. the code should burnt out at +- 10ms of the time set. \
The two last test test the code with 2 and 3 coders. To see if deadlock was take in account.\
./codexion 1 800 100 100 100 3 50 fifo \
./codexion 1 800 100 100 100 3 50 edf \
./codexion 2 800 100 100 100 3 50 fifo \
./codexion 3 800 100 100 100 3 50 fifo \

### Burnouts : 
./codexion 5 300 200 200 200 3 0 fifo
./codexion 5 300 200 200 200 3 0 edf

Ici 5 coders partagent 5 dongles avec 2 compiles possibles en même temps. Au moins un coder ne compilera pas avant 300 ms, donc un burnout est attendu. Vérifie :

le burnout s'affiche à moins de 10 ms environ après la date théorique (voir la limite exacte dans le sujet) ;
aucune ligne n'apparaît après le burnout ;
le programme se termine immédiatement ensuite.

### FIFO and EDF Comparaison :
Comparaison between Fifo and Edf, the result should be different : \
./codexion 5 450 200 100 100 5 0 fifo \
./codexion 5 450 200 100 100 5 0 edf \
./codexion 7 600 150 100 100 5 10 fifo \
./codexion 7 600 150 100 100 5 10 edf

### Large Numbers of coders tests :

Test a real large number of coders : \
./codexion 50 2000 50 50 50 5 5 fifo \
./codexion 200 5000 50 50 50 3 5 edf \
./codexion 200 410 200 200 200 3 0 fifo

# Thread synchronization mechanisms :

The program uses only POSIX primitives: pthread_mutex_t and pthread_cond_t. \There is no custom event implementation. \The shared stop flag, protected by a mutex, plays the role of a simple event that every thread checks.

Mutexes protect every piece of shared state: 

dongle.mutex protects each dongle's state (in_use, available_at, the waiting queue). The mutex is held only while making a decision, not during the whole compile, so a coder never blocks others while working.\
coder.data_mutex protects lst_compile and nb_ofcompile : the coder writes them, the monitor reads them, so both sides lock the same mutex.
stop_mutex protects the global stop flag, accessed through is_stopped() and set_stop(). No thread reads or writes it directly.
showmutex serializes logging, so lines from different threads never interleave.

Condition variables (one per dongle) let a coder sleep until its dongle may be available. A coder waits with pthread_cond_timedwait until the dongle is free, its cooldown has elapsed, and the coder is first in the queue (FIFO ticket or EDF deadline). Releasing a dongle calls pthread_cond_broadcast to wake the waiting neighbor. The timeout of 1 ms also lets waiting threads notice stop quickly.

Race conditions prevented

Two coders taking the same dongle: the in_use flag is checked and set under dongle.mutex, so only one coder can take it.
Monitor reading while a coder writes: both access lst_compile and nb_ofcompile under data_mutex, so the monitor never sees a half-updated value.
Messages printed after a burnout: print_burnout locks showmutex, sets stop, then prints. Any later print_log finds stop already set (checked inside showmutex) and prints nothing, so the burnout message is always the last line.

Coder–monitor communication goes through shared state, never through direct calls. Coders publish their progress in lst_compile and nb_ofcompile. The monitor polls them every millisecond. When it detects a burnout, or sees that every coder has finished, it raises stop. Every coder checks is_stopped() in its loops and sleeps, which are split into short steps, so all threads exit within about a millisecond.



# Ressources 
- https://www.youtube.com/playlist?app=desktop&list=PLfqABt5AS4FmuQf70psXrsMLEDQXNkLq2&ra=m : youtube playlist to understand how to use basic threading functions

- Peerlearning : For Guidances and compiling issues

- Ai was used when peerlearning and internet reaserch weren't enough to debug. It was also use to correct this readme wich was handwrighted.