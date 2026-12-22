# Description:

In this Subject, we will manipulate threads in c to understand the Basics. 

# Instructions:

# Resources:

# Blocking cases handled

## Explications

./codexion 4 800 100 100 100 3 50 fifo fonctionne:

./codexion 1 800 100 100 100 3 50 fifo burn out:

./codexion 5 300 200 200 200 3 0 fifo burn out

## Tests

### Parsing Tests:

./codexion                                  # aucun argument
./codexion 4 800 100 100 100 3 50           # un argument manquant
./codexion 4 800 100 100 100 3 50 fifo x    # un argument en trop
./codexion abc 800 100 100 100 3 50 fifo    # non numérique
./codexion 4 -800 100 100 100 3 50 fifo     # négatif
./codexion 4 800 100 100 100 3 50 lifo      # scheduler inconnu
./codexion 4 800 100 100 100 3 50 FIFO      # casse
./codexion 4 8x0 100 100 100 3 50 fifo      # nombre mélangé à du texte
./codexion 99999999999 800 100 100 100 3 50 fifo   # dépassement d'int
./codexion 0 800 100 100 100 3 50 fifo      # 0

# Thread synchronization mechanisms :

When two coders are waiting for a dongle, how do we choose who received it first ?
We are working with to way of synchronizing Threads, wich are FIFO(First In, First Out) and EDF (Earliest Deadline First):

FIFO serve the coder in the order of arrival. First to ask, first to get serve. It doesnt care about urgency.


EDF looks the coder who noeeds the most to code and give it a dongle, it's more efficient but less faire