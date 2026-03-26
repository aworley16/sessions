#include <stdio.h>
#include <stdlib.h>

#include <mpi.h>
#include <pmix.h>

int main(int argc, char **argv)
{
    MPI_Session session;
    pmix_proc_t myproc;
    pmix_status_t rc;

    /* --- Initialize PMIx first --- */
    rc = PMIx_Init(&myproc, NULL, 0);
    if (rc != PMIX_SUCCESS) {
        fprintf(stderr, "PMIx_Init failed\n");
        return 1;
    }

    printf("Child process: namespace=%s rank=%d\n",
           myproc.nspace, myproc.rank);

    /* --- Initialize MPI Sessions --- */
    MPI_Session_init(MPI_INFO_NULL, MPI_ERRORS_RETURN, &session);

    /*
     * At this point:
     * - The process is part of the same PMIx job universe
     * - You can use PMIx data to discover peers
     * - You can create MPI groups/communicators via MPI_Group_from_session_pset
     */

    /* Example: get the "mpi://WORLD" pset if available */
    MPI_Group group;
    MPI_Group_from_session_pset(session, "mpi://WORLD", &group);

    /* Now you can create communicators from this group */
    MPI_Comm comm;
    MPI_Comm_create_from_group(group, "dyn_comm",
                               MPI_INFO_NULL, MPI_ERRORS_RETURN, &comm);

    if (comm != MPI_COMM_NULL) {
        int rank, size;
        MPI_Comm_rank(comm, &rank);
        MPI_Comm_size(comm, &size);
        printf("Dynamic comm rank %d of %d\n", rank, size);
        MPI_Comm_free(&comm);
    }

    MPI_Group_free(&group);

    PMIx_Finalize(NULL, 0);
    MPI_Session_finalize(&session);
    return 0;
}
