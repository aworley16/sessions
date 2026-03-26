#include <stdio.h>
#include <stdlib.h>

#include <mpi.h>
#include <pmix.h>

int main(int argc, char **argv)
{
    MPI_Session session;
    MPI_Info info = MPI_INFO_NULL;
    pmix_proc_t myproc;
    pmix_status_t rc;

    /* --- Initialize MPI Sessions --- */
    MPI_Session_init(MPI_INFO_NULL, MPI_ERRORS_RETURN, &session);

    /* --- Initialize PMIx --- */
    rc = PMIx_Init(&myproc, NULL, 0);
    if (rc != PMIX_SUCCESS) {
        fprintf(stderr, "PMIx_Init failed\n");
        MPI_Session_finalize(&session);
        return 1;
    }

    printf("Parent process: namespace=%s rank=%d\n",
           myproc.nspace, myproc.rank);

    /* --- Spawn additional processes --- */
    pmix_app_t app;
    PMIX_APP_CONSTRUCT(&app);

    app.cmd = strdup("./child_app");   /* executable to launch */
    app.argv = NULL;
    app.env = NULL;
    app.maxprocs = 2;                   /* number of new processes */

    pmix_nspace_t child_nspace;
    rc = PMIx_Spawn(NULL, 0, &app, 1, child_nspace);
    if (rc != PMIX_SUCCESS) {
        fprintf(stderr, "PMIx_Spawn failed\n");
    } else {
        printf("Spawned new processes in namespace %s\n", child_nspace);
    }

    PMIX_APP_DESTRUCT(&app);

    /* --- Normal application work here --- */

    PMIx_Finalize(NULL, 0);
    MPI_Session_finalize(&session);
    return 0;
}
