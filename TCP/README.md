# Consegna Esonero TCP - Reti di Calcolatori a.a. 2026/27

## Dati del Gruppo
- **ID Gruppo:** `G33`
- **Componenti:**
  - Nicolò Tauro (Matricola: `859199`) - Github @niko6039
  - Alfio Tani (Matricola: `860862`) - Github @Alfio-9
  - Mattia Prezioso (Matricola: `864271`) - Github @Virweb

---

## Sistema Operativo di Sviluppo e Test
- **Sistema Operativo:** Windows 11, Linux Arch
- **Compilatore / Ambiente:** GCC (MinGW-w64) / Eclipse IDE for C/C++ Developers (CDT)

---

## Struttura della Cartella
- `clientTCP_G33/`: Progetto Eclipse del Client TCP
  - `src/main.c`: codice del client
  - `src/protocol.h`: costanti e struttura dati del protocollo
- `serverTCP_G33/`: Progetto Eclipse del Server TCP
  - `src/main.c`: codice del server
  - `src/protocol.h`: costanti e struttura dati del protocollo

---

## Protocollo implementato
1. Il server viene avviato sulla porta **27015** (di default) e resta **sempre in ascolto**.
2. Il client legge da tastiera l'IP e la porta del server (premendo invio si usano `127.0.0.1` e `27015`).
3. Il client richiede la connessione al server.
4. Il server stampa `connesso con il client il cui nome IP: <ip>`.
5. Il server invia al client la stringa `connessione avvenuta`.
6. Il client riceve la stringa e la stampa.
7. Il client legge da tastiera tre interi `n1 n2 n3` e li invia al server
   (struct di tre `int32_t` in network byte order).
8. Il server stampa `la somma di n1+n2-n3=res`.
9. Se `res = 100` il server invia `QUIT`, altrimenti invia il risultato `res`.
10. Il client stampa la stringa ricevuta: se è `QUIT` chiude la connessione e termina,
    altrimenti stampa il risultato e torna al passo 7.
11. Il server torna in ascolto di nuovi client.

Le stringhe server → client sono inviate in messaggi di dimensione fissa (`BUFFER_SIZE` = 64 byte)
e ricevute con un ciclo di `recv()` fino al completamento, per gestire correttamente lo stream TCP.

---

## Note di Compilazione ed Esecuzione
Il codice è scritto in **C portabile** ed è compatibile sia con Windows (Winsock2) che con sistemi Unix-like (POSIX sockets).

### 1. Tramite Eclipse CDT
1. `File -> Import -> General -> Existing Projects into Workspace`, selezionare come root la cartella `TCP/`
   e spuntare entrambi i progetti `clientTCP_G33` e `serverTCP_G33`.
2. Selezionare `serverTCP_G33` → `Project -> Build Project` (il linker è già configurato con la libreria `ws2_32`),
   poi tasto destro → `Run As -> Local C/C++ Application`.
3. Selezionare `clientTCP_G33` → `Build Project` → `Run As -> Local C/C++ Application`.
   Nella console del client inserire IP e porta (o premere invio per i valori di default) e poi i tre numeri.
   Per passare da una console all'altra usare il pulsante *Display Selected Console* della view Console.

### 2. Tramite Riga di Comando (GCC / MinGW)
Da eseguire all'interno della cartella del rispettivo progetto:
- **Windows (MinGW):**
  - Server: `gcc -o server src/main.c -lws2_32`
  - Client: `gcc -o client src/main.c -lws2_32`
- **Linux / macOS:**
  - Server: `gcc -o server src/main.c`
  - Client: `gcc -o client src/main.c`

Il server accetta opzionalmente la porta come argomento: `server 5000`.
