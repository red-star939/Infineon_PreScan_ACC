
/*********************************************************************************************************************/
/*-----------------------------------------------------Includes------------------------------------------------------*/
/*********************************************************************************************************************/
#include "Echo.h"
#include <string.h>
#include "lwip/opt.h"
#include "lwip/debug.h"
#include "lwip/stats.h"
#include "lwip/tcp.h"
#include <stdio.h> // For sprintf
#include <stdlib.h> // For atof

#include <stddef.h>
#include "MPC_sub.h"              /* Model header file */
#define STORAGE_SIZE_BYTES 256          /* Size in bytes of the space in memory allocated for storing incoming data */


enum EchoStates                         /* States of the session with the remote user                               */
{
    ES_NONE = 0,                        /* Session not completely initialized                                       */
    ES_ACCEPTED,                        /* Session assigned to a remote client and resources are being allocated    */
    ES_RECEIVING,                       /* Session is receiving data sent from remote client                        */
    ES_CLOSING                          /* Session is being closed and assigned resources will be deallocated       */
};

typedef struct tcp_pcb tcpPcb;          /* Define a more convenient type                                            */
typedef struct pbuf pBuf;               /* Define a more convenient type                                            */

typedef struct                          /* Session data structure used for communicating with a single remote client*/
{
    u8_t state;                         /* The current state for the session                                        */
    tcpPcb *pcb;                        /* Pointer to the TCP protocol control block used for this session          */
    pBuf *p;                            /* Pointer to the packet buffers used to store received packets             */
//    char storage[STORAGE_SIZE_BYTES];   /* Storage for the received strings                                         */


    /*입력 변수 개수에 따라 설정해주시면 됩니다. 입력이 5개이고 출력이 2개이면 아래와 같이 설정*/
    double input[5]; // Array for holding received float numbers
    double output[4];

    uint16 nextFreeStoragePos;          /* Position of the next free position in the storage array                  */
} EchoSession;


extern ExtU_MPC_sub_T MPC_sub_U;
extern ExtY_MPC_sub_T MPC_sub_Y;

 tcpPcb *g_echoPcb;                              /* Pointer to the TCP protocol control block */
 EchoSession *g_debugSession = NULL;



 /*디버깅 변수*/
 volatile uint32 g_tcpAccepted = 0;       // TCP 연결 성공 횟수
 volatile uint32 g_recvCalled = 0;        // echoRecv 호출 횟수
 volatile uint32 g_unpackCalled = 0;      // echoUnpack 호출 횟수
 volatile uint32 g_whileEntered = 0;      // while 루프 진입 횟수
 volatile uint32 g_ifConditionOK = 0;     // if 조건 통과 횟수
 volatile uint32 g_dataReceived = 0;      // memcpy 실행 횟수
 volatile uint32 g_mpcExecuted = 0;       // MPC 실행 횟수
 volatile uint16 g_lastPos = 0;           // 마지막 위치
 volatile uint16 g_nextFreePos = 0;       // nextFreeStoragePos 값
 volatile uint16 g_ptrLen = 0;            // 받은 패킷 길이 (바이트)
 volatile uint16 g_floatCount = 0;        // 패킷의 float 개수
 volatile uint16 g_totalWouldBe = 0;      // 합계 (pos + floatCount)




/*함수 선언부*/
err_t echoAccept (void *arg, tcpPcb *newPcb, err_t err);            /* Accept callback is called every time a client establishes a new connection                   */
err_t echoRecv (void *arg, tcpPcb *tpcb, pBuf *p, err_t err);       /* Recv callback is called every time data is received through the TCP connection               */
void echoError (void *arg, err_t err);                              /* Error callback is called if a fatal error has already occurred on the connection             */
err_t echoPoll (void *arg, tcpPcb *tpcb);                           /* Poll function is called periodically by the TCP stack                                        */
err_t echoSent (void *arg, tcpPcb *tpcb, u16_t len);                /* Sent callback is called when TCP data has successfully been delivered to the remote host     */
void echoSend (tcpPcb *tPcb, EchoSession *es);                      /* Send function enqueues TCP data to be delivered to the remote client                         */
void echoUnpack (tcpPcb *tPcb, EchoSession *es);                    /* Unpack function dequeues data from the package buffer and copies it in the session storage   */
void echoClose (tcpPcb *tPcb, EchoSession *es);                     /* Close function closes a TCP connection and deallocates session resources                     */





/*함수 구현부*/
/*********************************************************************************************************************/
/*---------------------------------------------Function Implementations----------------------------------------------*/
/*********************************************************************************************************************/
/* Function to initialize the ECHO program */


void echoInit(void)
{
    int a = 0;
    g_echoPcb = tcp_new();                                          /* Create a new TCP protocol control block                                                      */
    if (g_echoPcb != NULL)                                          /* If the creation was successful...                                                            */
    {
        err_t err = tcp_bind(g_echoPcb, IP_ADDR_ANY, 80);           /* ...bind the TCP procotol control block to any local address and local port 80.               */
        if (err == ERR_OK)                                          /* If the binding was successful...                                                             */
        {
            g_echoPcb = tcp_listen(g_echoPcb);                      /* ...set the TCP control block able to accept incoming connections.                            */
            tcp_accept(g_echoPcb, echoAccept);                      /* Configure the callback function to be called when a new connection is established.           */
            a++;
        }
        else
        {
            LWIP_DEBUGF(ECHO_DEBUG | LWIP_DBG_STATE, ("Echo: unable to bind to any address on port 80.\n"));
        }
    }
    else
    {
        LWIP_DEBUGF(ECHO_DEBUG | LWIP_DBG_STATE, ("Echo: unable to create a TCP control block.\n"));
    }
}
err_t tmp_connected_fn(void *arg, struct tcp_pcb *tpcb, err_t err){
    return ERR_OK;
}


/*TCP서버에 새로운 클라이언트가 연결될 때 자동으로 호출되는 콜백 함수*/
err_t echoAccept(void *arg, tcpPcb *newPcb, err_t err)
{
    LWIP_UNUSED_ARG(arg);                                               /* Eliminate compiler warning about unused arguments                                        */
    LWIP_UNUSED_ARG(err);                                               /* Eliminate compiler warning about unused arguments                                        */

    err_t retErr;                                                       /* Allocate memory for function return value                                                */
    EchoSession *es = (EchoSession*) mem_malloc(sizeof(EchoSession));   /* Allocate memory for the session data                                                     */
    if (es != NULL)                                                     /* If memory allocation was successful the session can be initialized                       */
    {
        g_tcpAccepted++;//디버깅코드
        es->state = ES_ACCEPTED;                                        /* The new session has been accepted                                                        */
        es->pcb = newPcb;                                               /* A pointer to the TCP control block to use for this session is saved in the session       */
        es->p = NULL;                                                   /* The packet buffer for received data is initially empty                                   */

        memset(es->input, 0, 5 * sizeof(double));
        memset(es->output, 0, 4 * sizeof(double));
        /* 배열의 모든 바이트를 0으로 채워서 초기값 0.0f로 만드는 코드  */
        /* input,output으로 받을거기떄문에 초기화시켜놓음   */


        es->nextFreeStoragePos = 0;                                     /* The first free position in the received data array is the beginning of the array         */

        tcp_arg(newPcb, es);                                            /* Specify that the session shall be passed as argument to every callback function          */
        tcp_recv(newPcb, echoRecv);                                     /* Configure the callback function to be called when new data is received                   */
        tcp_sent(newPcb, echoSent);                                     /* Configure the callback function to be called when new data is sent                       */
        tcp_err(newPcb, echoError);                                     /* Configure the callback function to be called when a fatal connection error occurs        */
        tcp_poll(newPcb, echoPoll, 0);                                  /* Configure the callback function to be periodically called by TCP
                                                                         * The time interval is specified as multiple of the TCP coarse timer interval, which is
                                                                         * called twice a second                                                                    */
        retErr = ERR_OK;                                                /* Set the return value when no error occured                                               */

    }
    else                                                                /* If it was not possible to allocate the necessary memory for the session...               */
    {
        retErr = ERR_MEM;                                               /* ... set the return value to "Out of memory".                                             */
    }
    return retErr;                                                      /* Return result                                                                            */
}



/*TCP를 통해 데이터가 수신될 때마다 자동으로 호출되는 콜백 함수 */
err_t echoRecv (void *arg, tcpPcb *tpcb, pBuf *p, err_t err)
{
    g_recvCalled++;//디버깅코드
    err_t retErr;                                                       /* Allocate memory for function return value                                                */
    EchoSession *es = (EchoSession*) arg;                               /* Get a pointer to the current session                                                     */

    if (p == NULL)                                                      /* If there is no enqueued received data after the RECV callback was called, it means the   */
    {                                                                   /* remote client closed the connection in the meanwhile                                     */
        es->state = ES_CLOSING;                                         /* Set the state of this session to CLOSING in order to free its resources                  */
        if (es->p == NULL)                                              /* If the session does not have any leftover unprocessed data...                            */
        {
            echoClose(tpcb, es);                                        /* ... close the session and free its resources.                                            */
        }
        else                                                            /* If the session does have leftover unprocessed data...                                    */
        {
            echoUnpack(tpcb, es);                                       /* ... process unprocessed data ...                                                         */
            echoSend(tpcb, es);                                         /* ... and send processed data.                                                             */
        }
        retErr = ERR_OK;                                                /* Signal a successful outcome                                                              */
    }
    else if (err != ERR_OK)                                             /* If there was an error while receiving data...                                            */
    {
        /* Cleanup, for unkown reason */
        if (p != NULL)                                                  /* ... if some data was received and stored...                                              */
        {
            es->p = NULL;                                               /* ... invalidate the unprocessed data contained in the session.                            */
            pbuf_free(p);                                               /* Dereference and deallocate last received data which is probably corrupted                */
        }
        retErr = err;                                                   /* Propagate the error                                                                      */
    }
    else if (es->state == ES_ACCEPTED)                                  /* If the current session is in state ACCEPTED...                                           */
    {
        es->state = ES_RECEIVING;                                       /* ... change its state to RECEIVING.                                                       */
        es->p = p;                                                      /* Set the unprocessed data buffer of the session to the received one                       */
        echoUnpack(tpcb, es);                                           /* Perform a first incoming data processing                                                 */
        echoSend(tpcb, es);                                             /* Send the first echo to remote client                                                     */
        retErr = ERR_OK;                                                /* Signal a successful outcome                                                              */
    }
    else if (es->state == ES_RECEIVING)                                 /* If the current session was already receiving data...                                     */
    {
        if (es->p == NULL)                                              /* ... and no unprocessed data is contained in the session...                               */
        {
            es->p = p;                                                  /* ... set the unprocessed data buffer of the session to the received one                   */
            echoUnpack(tpcb, es);                                       /* Process the incoming data                                                                */
            echoSend(tpcb, es);                                         /* Send an echo to the remote client                                                        */
        }
        else                                                            /* If the session still contains some unprocessed received data...                          */
        {
            pBuf *ptr = es->p;                                          /* ... create a local reference for the received data                                       */
            pbuf_chain(ptr, p);                                         /* Chain the old unprocessed data contained in the session with the new one                 */
        }
        retErr = ERR_OK;                                                /* Signal a successful outcome                                                              */
    }
    else                                                                /* If we got new incoming data in an unknown state, discard the data                        */
    {
        tcp_recved(tpcb, p->tot_len);                                   /* Mark the incoming data as received                                                       */
        es->p = NULL;                                                   /* Invalidate the unprocessed data contained in the session                                 */
        pbuf_free(p);                                                   /* Dereference and deallocate last received data                                            */
        retErr = ERR_OK;                                                /* Signal a successful outcome                                                              */
    }
    return retErr;                                                      /* Return result                                                                            */
}

/* Error callback: it is called if a fatal error has already occurred on the connection */
void echoError(void *arg, err_t err)
{
    LWIP_UNUSED_ARG(err);                                               /* Eliminate compiler warning about unused arguments                                        */

    EchoSession *es = (EchoSession*) arg;                               /* Get a pointer to the current session                                                     */

    if (es != NULL)                                                     /* If a session exists we cannot do anything with it anymore, since the fatal error         */
    {                                                                   /* occurred ...                                                                             */
        mem_free(es);                                                   /* ... free memory assigned to the session                                                  */
    }
}

/* Poll function: it is called periodically by the TCP stack */

/*밀린데이터가 있는지 처리하는 빽업로직*/
err_t echoPoll(void *arg, tcpPcb *tpcb)
{
    err_t retErr;                                                       /* Allocate memory for function return value                                                */
    EchoSession *es = (EchoSession*) arg;                               /* Get a pointer to the current session                                                     */

    if (es != NULL)                                                     /* If a session exists ...                                                                  */
    {
        if (es->p != NULL ||                                            /* ... and if the session has any leftover unprocessed data...                              */
            es->nextFreeStoragePos != 0)                                /* ... or there is still data in the session storage to send back...                        */
        {
            echoUnpack(tpcb, es);                                       /* ... process unprocessed data ...                                                         */
            echoSend(tpcb, es);                                         /* ... and send processed data.                                                             */
        }
        else                                                            /* If the session has no leftover unprocessed data...                                       */
        {
            if (es->state == ES_CLOSING)                                /* ... and the session was marked for being closed...                                       */
            {
                echoClose(tpcb, es);                                    /* ... close the session and free its resources.                                            */
            }
        }
        retErr = ERR_OK;                                                /* Signal a successful outcome                                                              */
    }
    else                                                                /* If no session exists something went wrong, the TCP connection has to be aborted          */
    {
        tcp_abort(tpcb);                                                /* Abort the TCP connection                                                                 */
        retErr = ERR_ABRT;                                              /* Propagate the abort error                                                                */
    }
    return retErr;                                                      /* Return result                                                                            */
}




/*TCP 신호가 시뮬링크에 전달된 후 자동으로 호출되는 콜백함수 */
err_t echoSent(void *arg, tcpPcb *tpcb, u16_t len)
{
    LWIP_UNUSED_ARG(len);                                               /* Eliminates compiler warning about unused arguments                                       */

    EchoSession *es = (EchoSession*) arg;                               /* Get a pointer to the current session                                                     */

    if (es->p != NULL )                                                 /* If the session has any leftover unprocessed data...                                      */
    {
        echoUnpack(tpcb, es);                                           /* ... process unprocessed data ...                                                         */
        echoSend(tpcb, es);                                             /* ... and send processed data.                                                             */
    }
    else                                                                /* If the session has no leftover unprocessed data...                                       */
    {
        if (es->state == ES_CLOSING)                                    /* ... and the session was marked for being closed...                                       */
        {
            echoClose(tpcb, es);                                        /* ... close the session and free its resources.                                            */
        }
    }
    return ERR_OK;                                                      /* Return successful result                                                                 */
}

/* Send function: enqueues TCP data to be delivered to the remote client */

/*신호 송신 코드*/
void echoSend(tcpPcb *tpcb, EchoSession *es)
{
    err_t wrErr = ERR_OK;
    if(es->nextFreeStoragePos == 0)                                     /* If the next free position in the storage array is the beginning of the array, there is   */
    {                                                                   /* nothing to send                                                                          */
        return;
    }

    if(es->nextFreeStoragePos < 5)
    {                                                                   /* ... do not send yet. Wait for the string to be echoed to terminate                       */
        return;                                                         /* or the storage to completely fill.                                                       */
    }


    uint8_t* buffer = (uint8_t*)es->output;

    wrErr |= tcp_write(tpcb, buffer, 4 * sizeof(double), 1);   /* Enqueue the string stored in the session for sending                                     */
    if(wrErr == ERR_OK)                                                 /* If data was correctly enqueued for TCP transmission ...                                  */
    {
        es->nextFreeStoragePos = 0;                                     /* ... remove sent data from the session storage.                                           */
    }
}

/* Unpack function: dequeues data from the package buffer and copies it in the session storage */

void echoUnpack(tcpPcb *tpcb, EchoSession *es)
  {
      pBuf *ptr;

      g_unpackCalled++;

      while ((es->p != NULL))
      {
          g_whileEntered++; //디버깅코드
          ptr = es->p;

          g_nextFreePos = es->nextFreeStoragePos;
          g_ptrLen = ptr->len;
          g_floatCount = ptr->len / sizeof(double);
          g_totalWouldBe = g_nextFreePos + g_floatCount;

          //  패킷 데이터 포인터
          double* packetData = (double*)ptr->payload;
          uint16 totalDoubles = ptr->len / sizeof(double);  // 전체 개수
          uint16 processedDoubles = 0;  // 처리한 개수

          //  패킷 안에서 5개씩 반복 처리
          while (processedDoubles < totalDoubles)
          {
              uint16 available = 5 - es->nextFreeStoragePos;  // 남은 공간
              uint16 remaining = totalDoubles - processedDoubles;  // 남은 데이터
              uint16 toReceive = (remaining < available) ? remaining : available;

              if (toReceive > 0) {
                  g_ifConditionOK++;

                  //  toReceive 개수만큼 복사
                  memcpy(&es->input[es->nextFreeStoragePos],
                         &packetData[processedDoubles],  // 현재 위치부터
                         toReceive * sizeof(double));

                  es->nextFreeStoragePos += toReceive;
                  processedDoubles += toReceive;
                  g_dataReceived++;
                  g_lastPos = es->nextFreeStoragePos;

                  // 5개가 모였으면 MPC 실행
                  if (es->nextFreeStoragePos == 5) {
                      g_mpcExecuted++;

                      // MPC 실행
                      MPC_sub_U.Egoval  = es->input[0];
                      MPC_sub_U.Range = es->input[1];
                      MPC_sub_U.FC_velocity = es->input[2];
                      MPC_sub_U.RPM = es->input[3];
                      MPC_sub_U.GEAR = es->input[4];

                      MPC_sub_step();

                      es->output[0] = MPC_sub_Y.throttle;
                      es->output[1] = MPC_sub_Y.brake;
                      es->output[2] = MPC_sub_Y.drive_mode;
                      es->output[3] = MPC_sub_Y.target_gear;

                      //  출력 전송
                      echoSend(tpcb, es);

                      //  다음 세트를 위해 리셋
                      es->nextFreeStoragePos = 0;
                  }
              }
          }

          // 패킷 처리 완료
          u16_t plen = ptr->len;
          es->p = ptr->next;
          if (es->p != NULL) {
              pbuf_ref(es->p);
          }

          u8_t freed;
          do {
              freed = pbuf_free(ptr);
          } while (freed == 0);

          tcp_recved(tpcb, plen);
      }
}

/* Close function: closes a TCP connection and deallocates session resources */
void echoClose(tcpPcb *tpcb, EchoSession *es)
{
    tcp_arg(tpcb, NULL);                                                /* Set the argument passed to every callback to NULL                                        */
    tcp_sent(tpcb, NULL);                                               /* Set the data sent callback to NULL                                                       */
    tcp_recv(tpcb, NULL);                                               /* Set the data received callback to NULL                                                   */
    tcp_err(tpcb, NULL);                                                /* Set the data error callback to NULL                                                      */
    tcp_poll(tpcb, NULL, 0);                                            /* Set the periodical callback to NULL                                                      */

    if (es != NULL)                                                     /* If a session still exists...                                                             */
    {
        mem_free(es);                                                   /* ...free memory assigned to the session.                                                  */
    }
    tcp_close(tpcb);                                                    /* Close the TCP connection                                                                 */
}
