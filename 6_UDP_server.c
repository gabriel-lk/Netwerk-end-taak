#ifdef _WIN32
	#define _WIN32_WINNT _WIN32_WINNT_WIN7
	#include <winsock2.h> //for all socket programming
	#include <ws2tcpip.h> //for getaddrinfo, inet_pton, inet_ntop
	#include <stdio.h> //for fprintf, perror
	#include <unistd.h> //for close
	#include <stdlib.h> //for exit
	#include <string.h> //for memset
	#include <time.h> //for rand
	void OSInit( void )
	{
		WSADATA wsaData;
		int WSAError = WSAStartup( MAKEWORD( 2, 0 ), &wsaData ); 
		if( WSAError != 0 )
		{
			fprintf( stderr, "WSAStartup errno = %d\n", WSAError );
			exit( -1 );
		}
	}
	void OSCleanup( void )
	{
		WSACleanup();
	}
	#define perror(string) fprintf( stderr, string ": WSA errno = %d\n", WSAGetLastError() )
#else
	#include <sys/socket.h> //for sockaddr, socket, socket
	#include <sys/types.h> //for size_t
	#include <netdb.h> //for getaddrinfo
	#include <netinet/in.h> //for sockaddr_in
	#include <arpa/inet.h> //for htons, htonl, inet_pton, inet_ntop
	#include <errno.h> //for errno
	#include <stdio.h> //for fprintf, perror
	#include <unistd.h> //for close
	#include <stdlib.h> //for exit
	#include <string.h> //for memset

	int OSInit( void ) {}
	int OSCleanup( void ) {}
    
#endif

int initialization();
void execution( int internet_socket );
void cleanup( int internet_socket );

void set_timeout( int socket, DWORD microseconds ){
	
	setsockopt(socket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&microseconds, sizeof(microseconds));
}




int main( int argc, char * argv[] )
{
    srand(time(NULL));
	
	//////////////////
	 //Initialization//
	//////////////////

	OSInit();

	int internet_socket = initialization();

	 /////////////
	//Execution//
   /////////////

	execution( internet_socket );


	 ////////////
	//Clean up//
   ////////////

	cleanup( internet_socket );

	OSCleanup();

	return 0;
}

int initialization()
{
	//Step 1.1
	struct addrinfo internet_address_setup;
	struct addrinfo * internet_address_result;
	memset( &internet_address_setup, 0, sizeof internet_address_setup );
	internet_address_setup.ai_family = AF_INET;
	internet_address_setup.ai_socktype = SOCK_DGRAM;
	internet_address_setup.ai_flags = AI_PASSIVE;
	int getaddrinfo_return = getaddrinfo( NULL, "52761", &internet_address_setup, &internet_address_result );
	if( getaddrinfo_return != 0 )
	{
		fprintf( stderr, "getaddrinfo: %s\n", gai_strerror( getaddrinfo_return ) );
		exit( 1 );
	}

	
	int internet_socket = -1;
	struct addrinfo * internet_address_result_iterator = internet_address_result;
	while( internet_address_result_iterator != NULL )
	{
		//Step 1.2
		internet_socket = socket( internet_address_result_iterator->ai_family, internet_address_result_iterator->ai_socktype, internet_address_result_iterator->ai_protocol );
		if( internet_socket == -1 )
		{
			perror( "socket" );
		}
		else
		{
			//Step 1.3
			int bind_return = bind( internet_socket, internet_address_result_iterator->ai_addr, internet_address_result_iterator->ai_addrlen );
			if( bind_return == -1 )
			{
				close( internet_socket );
				perror( "bind" );
			}
			else
			{
				break;
			}
		}
		internet_address_result_iterator = internet_address_result_iterator->ai_next;
	}

	freeaddrinfo( internet_address_result );

	if( internet_socket == -1 )
	{
		fprintf( stderr, "socket: no valid socket address found\n" );
		exit( 2 );
	}

	return internet_socket;
}

void execution( int internet_socket )
{
	int geheimegetal = rand() % 100;

	while(1)
	{
	//Step 2.1
	set_timeout( internet_socket, 0 );
	int geheimegetal = rand() % 100;
	int number_of_bytes_received = 0;
	int eerste_gok = 0;
	char buffer[1000];
	struct sockaddr_storage client_internet_address;
	socklen_t client_internet_address_length = sizeof client_internet_address;
    client_internet_address_length = sizeof client_internet_address;
	number_of_bytes_received = recvfrom( internet_socket, buffer, ( sizeof buffer ) - 1, 0, (struct sockaddr *) &client_internet_address, &client_internet_address_length );
	
	printf("Geheime getal: %d\n", geheimegetal);
	
	
	struct sockaddr_storage winnaar_adres = client_internet_address;
	socklen_t winnaar_adres_length = client_internet_address_length;
	if( number_of_bytes_received == -1 )
	{
		perror( "recvfrom" );
	}
	else
	{
		buffer[number_of_bytes_received] = '\0';
		eerste_gok = atoi(buffer);
		printf( "Received : %s\n", buffer );
	}
	
	int kleinste_verschil = abs( geheimegetal - eerste_gok);

// ik will stopen..

DWORD timeout_ms = 8000; // 8sconds
set_timeout( internet_socket, timeout_ms ); 
 
//Step 2.2
while(1)
{   
	
    number_of_bytes_received = recvfrom( internet_socket, buffer, ( sizeof buffer ) - 1, 0, (struct sockaddr *) &client_internet_address, &client_internet_address_length );
	
	if( number_of_bytes_received == -1 )
	{
	  
	  printf("Timeout gehaad, geen gok ontvangen binnen de tijdslimiet van %d seconden \n", timeout_ms / 1000);
	  break;
	}
	else
	{

	    buffer[number_of_bytes_received] = '\0';
	    if(strcmp(buffer,"konami") == 0  || strcmp(buffer,"KONAMI") == 0)
	    {
	        char msg[20];
		    sprintf(msg,"%d",geheimegetal);
		    sendto(internet_socket, msg, strlen(msg) + 1, 0, (struct sockaddr *)&client_internet_address, client_internet_address_length);
            continue;
	    }

	eerste_gok = atoi(buffer); 
	printf( "Received : %s\n", buffer );
    }
    //waaneer je op tijd een gok ingetijpt 
    int again = atoi(buffer);
    int nieuw_verschil = abs( geheimegetal - again);

    if (nieuw_verschil < kleinste_verschil)
    {
	kleinste_verschil = nieuw_verschil;
	winnaar_adres = client_internet_address;
	winnaar_adres_length = client_internet_address_length;
	}
	
    if (  timeout_ms > 10)
    { //haveert de tijd in twee
	    timeout_ms = timeout_ms / 2;
	    set_timeout( internet_socket, timeout_ms );
    }
    	
}
    sendto( internet_socket, "You Won??", 9, 0, (struct sockaddr *) &winnaar_adres, winnaar_adres_length );

	set_timeout(internet_socket, 16000); // 16 seconds
	int winnaar_is_af = 0;

	while( recvfrom( internet_socket, buffer, ( sizeof buffer ) - 1, 0, (struct sockaddr *) &client_internet_address, &client_internet_address_length ) != -1 )
	{
		// Iemand stuurde te laat -> stuur altijd "You lost !" terug
		sendto( internet_socket, "You lost!!", 10, 0, (struct sockaddr *) &client_internet_address, client_internet_address_length );


		// Was dit de winnaar zelf? Dan verliest hij zijn winst!
		if( memcmp( &client_internet_address, &winnaar_adres, sizeof(struct sockaddr_in) ) == 0 )
		{
		     winnaar_is_af = 1;
		}
	}

	// De 16 seconden zijn om! Stuur "You won !!" als de winnaar netjes gewacht heeft
	if( winnaar_is_af == 0 )
	{
		sendto( internet_socket, "You won!!", 9, 0, (struct sockaddr *) &winnaar_adres, winnaar_adres_length );
	}
	geheimegetal = rand() % 100;
  }
}

void cleanup( int internet_socket )
    {
	    //Step 3.1
	    close( internet_socket );
    }
