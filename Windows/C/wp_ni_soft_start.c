
//#include "stdafx.h" // enable if using Visual Studio precompiled headers

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "C_SglxApi.h"
#include <stdio.h>

// Edit the server address/port here
static const char*  addr = "localhost";
static int          port = 4142;




// Plays wave 'jwave' at NI channel AO-0.
// Playback is triggered by software command.
//
void wp_ni_soft_start()
{
    // Handle to SpikeGLX
    void    *hSglx = c_sglx_createHandle();

    if( c_sglx_connect( hSglx, addr, port ) ) {

        // Load the wave plan, select software triggering, infinite looping
        const char  *out_chan  = "PXI1Slot6_2/ao0";
        const char  *wave_name = "jwave";
        const char  *trig_term = "software";
        int         trig_mode  = 0;
        if( !c_sglx_ni_wave_load_arm( hSglx, out_chan, wave_name, trig_term, trig_mode ) )
            goto error;

        // Start playback now
        bool    start = true;
        if( !c_sglx_ni_wave_startstop( hSglx, out_chan, start ) )
            goto error;

        // This section demonstrates a method to capture your
        // wave plan in action. The best pause parameters will
        // depend upon the duration of your wave plan and how
        // fast your SpikeGLX graphs are sweeping
        //
        // Let this play for 1 second
        // Then pause the SpikeGLX Graphs Window for 2 seconds
        // Then resume Graphs for 5 seconds
        Sleep( 1000 );
        c_sglx_pause_graphs( hSglx, true );
        Sleep( 2000 );
        c_sglx_pause_graphs( hSglx, false );
        Sleep( 5000 );

        // Stop playback
        start = false;
        if( !c_sglx_ni_wave_startstop( hSglx, out_chan, start ) )
            goto error;
    }
    else {
error:
        printf( "error [%s]\n", c_sglx_getError( hSglx ) );
    }

    c_sglx_close( hSglx );
    c_sglx_destroyHandle( hSglx );
}


