#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

void merge(int* data0, int* data1, int len0, int len1, int* merged) {
  int i = 0;
  int j = 0;
  while (i < len0 || j < len1) {
    if (j >= len1) {
      merged[i + j] = data0[i];
      i += 1;
    } else if (i >= len0) {
      merged[i + j] = data1[j];
      j += 1;
    } else {
      int x = data0[i];
      int y = data1[j];
      if (x < y) {
        merged[i + j] = data0[i];
        i += 1;
      } else {
        merged[i + j] = data1[j];
        j += 1;
      }
    }
  }
}

void merge_sort(int* data, int length, int* sorted) {
  if (length == 1) {
    sorted[0] = data[0];
  } else if (length > 1) {
    int l0 = length / 2;
    int l1 = length - l0;
    int* s0 = malloc(sizeof(int) * l0);
    int* s1 = malloc(sizeof(int) * l1);
    merge_sort(&data[0], l0, s0);
    merge_sort(&data[l0], l1, s1);
    merge(s0, s1, l0, l1, sorted);
    free(s0);
    free(s1);
  }
}

double try_merge_sort(int n) {
  int myid, numproc;
  MPI_Comm_size(MPI_COMM_WORLD, &numproc);
  MPI_Comm_rank(MPI_COMM_WORLD, &myid);
  MPI_Status st; // nullptr回避

  int* data = malloc(sizeof(int) * n);
  int* sorted = malloc(sizeof(int) * n);
  int* sorted_final = malloc(sizeof(int) * n);
  int half_front = n / 2;
  int half_back = n - half_front;
  double t0, t1;

  // 配列生成
  srand(42);
  if (myid == 0) {
    for (int i = 0; i < n; i++) {
      int r = rand();
      data[i] = r;
    }
  }

  // 半分をrank 0 -> rank 1に転送
  if (myid == 0) {
    MPI_Send(&data[half_front], half_back, MPI_INT, 1, 0, MPI_COMM_WORLD);
  } else if (myid == 1) {
    MPI_Recv(&data[half_front], half_back, MPI_INT, 0, 0, MPI_COMM_WORLD, &st);
  }

  MPI_Barrier(MPI_COMM_WORLD);
  t0 = MPI_Wtime();

  // 各自sort
  MPI_Barrier(MPI_COMM_WORLD);
  if (myid == 0) {
    merge_sort(data, half_front, sorted);
  } else if (myid == 1) {
    merge_sort(&data[half_front], half_back, &sorted[half_front]);
  }

  // rank 1 -> rank 0に返す
  MPI_Barrier(MPI_COMM_WORLD);
  if (myid == 1) {
    MPI_Send(&sorted[half_front], half_back, MPI_INT, 0, 0, MPI_COMM_WORLD);
  } else if (myid == 0) {
    MPI_Recv(&sorted[half_front], half_back, MPI_INT, 1, 0, MPI_COMM_WORLD,
             &st);
  }

  // merge
  MPI_Barrier(MPI_COMM_WORLD);
  if (myid == 0) {
    merge(sorted, &sorted[half_front], half_front, half_back, sorted_final);
  }

  // 半分をrank 0 -> rank 1に転送
  MPI_Barrier(MPI_COMM_WORLD);
  if (myid == 0) {
    MPI_Send(&sorted_final[half_front], half_back, MPI_INT, 1, 0, MPI_COMM_WORLD);
  } else if (myid == 1) {
    MPI_Recv(&sorted_final[half_front], half_back, MPI_INT, 0, 0, MPI_COMM_WORLD, &st);
  }

  MPI_Barrier(MPI_COMM_WORLD);
  t1 = MPI_Wtime();

  free(data);
  free(sorted);

  return t1 - t0;
}

int main(int argc, char** argv) {
  double time_limit = 0.2;

  MPI_Init(&argc, &argv);
  int myid, numproc;
  MPI_Comm_size(MPI_COMM_WORLD, &numproc);
  MPI_Comm_rank(MPI_COMM_WORLD, &myid);

  int n = 1;
  bool end = false;
  while (!end) {
    double t = try_merge_sort(n);
    MPI_Barrier(MPI_COMM_WORLD);

    end = t > time_limit;
    if (myid == 0) {
        printf("n: %d t: %lf\n", n, t);
    }
    n *= 2;
  }

  MPI_Finalize();
  return 0;
}
