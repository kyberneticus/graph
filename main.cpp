#include <iomanip>
#include <iostream>
#include <string>
using namespace std;

const int MAX_VERTICES = 10;
const string BORDER(42, '=');

void dfs(int simpulSaatIni, int jumlahSimpul, int matriksAdj[][MAX_VERTICES],
         bool visited[]) {
  visited[simpulSaatIni] = true;
  cout << simpulSaatIni + 1 << " ";

  for (int i = 0; i < jumlahSimpul; i++) {
    if (matriksAdj[simpulSaatIni][i] > 0 && !visited[i])
      dfs(i, jumlahSimpul, matriksAdj, visited);
  }
}

void bfs(int simpulAwal, int jumlahSimpul, int matriksAdj[][MAX_VERTICES],
         bool visited[]) {
  int antrean[MAX_VERTICES];
  int front = 0, back = 0;
  visited[simpulAwal] = true;
  antrean[back++] = simpulAwal;

  while (front < back) {
    int cur = antrean[front++];
    cout << cur + 1 << " ";

    for (int i = 0; i < jumlahSimpul; i++) {
      if (matriksAdj[cur][i] > 0 && !visited[i]) {
        visited[i] = true;
        antrean[back++] = i;
      }
    }
  }
}

bool cariSiklus(int now, int awal, int jumlah, int jumlahSimpul,
                int matriksAdj[][MAX_VERTICES], bool visited[]) {
  bool hasil;

  if (jumlah == jumlahSimpul) {
    hasil = matriksAdj[now][awal] > 0;
  } else {
    hasil = false;
    for (int i = 0; i < jumlahSimpul; i++) {
      if (matriksAdj[now][i] > 0 && visited[i] == false) {
        visited[i] = true;
        hasil = cariSiklus(i, awal, jumlah + 1, jumlahSimpul, matriksAdj,
                           visited);
        if (hasil)
          break;
        visited[i] = false;
      }
    }
  }
  return hasil;
}

bool cariLintasan(int now, int jumlah, int jumlahSimpul,
                  int matriksAdj[][MAX_VERTICES], bool visited[]) {
  bool hasil;

  if (jumlah == jumlahSimpul) {
    hasil = true;
  } else {
    hasil = false;
    for (int i = 0; i < jumlahSimpul; i++) {
      if (matriksAdj[now][i] > 0 && visited[i] == false) {
        visited[i] = true;
        hasil = cariLintasan(i, jumlah + 1, jumlahSimpul, matriksAdj, visited);
        if (hasil)
          break;
        visited[i] = false;
      }
    }
  }
  return hasil;
}

void resetVisited(int jumlahSimpul, bool visited[]) {
  for (int i = 0; i < jumlahSimpul; i++)
    visited[i] = false;
}

bool cekMatriks(int jenisGraf, int jumlahSimpul,
                int matriksAdj[][MAX_VERTICES]) {
  for (int i = 0; i < jumlahSimpul; i++) {
    for (int j = 0; j < jumlahSimpul; j++) {
      if (matriksAdj[i][j] < 0) {
        cout << "Nilai matriks tidak valid" << endl;
        return false;
      }
      if (jenisGraf == 1 && matriksAdj[i][j] != matriksAdj[j][i]) {
        cout << "Matriks harus simetris" << endl;
        return false;
      }
    }
  }
  return true;
}

bool cekTerhubung(int jumlahSimpul, int matriksAdj[][MAX_VERTICES]) {
  bool visited[MAX_VERTICES] = {};
  int antrean[MAX_VERTICES];
  int front = 0, back = 0;
  visited[0] = true;
  int hitung = 1;
  antrean[back++] = 0;

  while (front < back) {
    int cur = antrean[front++];
    for (int i = 0; i < jumlahSimpul; i++) {
      if ((matriksAdj[cur][i] > 0 || matriksAdj[i][cur] > 0) && !visited[i]) {
        visited[i] = true;
        hitung++;
        antrean[back++] = i;
      }
    }
  }
  return hitung == jumlahSimpul;
}

void cekEuler(int jenisGraf, int jumlahSimpul,
              int matriksAdj[][MAX_VERTICES]) {
  if (!cekTerhubung(jumlahSimpul, matriksAdj)) {
    cout << "Graf tidak terhubung" << endl;
    return;
  }

  if (jenisGraf == 1) {
    int ganjil = 0;
    for (int i = 0; i < jumlahSimpul; i++) {
      int derajat = 0;
      for (int j = 0; j < jumlahSimpul; j++)
        derajat += matriksAdj[i][j];
      derajat += matriksAdj[i][i]; // loop dihitung dua kali
      if (derajat % 2 != 0)
        ganjil++;
    }

    if (ganjil == 0)
      cout << "Graf Euler" << endl;
    else if (ganjil == 2)
      cout << "Graf Semi Euler" << endl;
    else
      cout << "Bukan Graf Euler atau Semi Euler" << endl;
  } else {
    int plus = 0, minus = 0, lain = 0;
    for (int i = 0; i < jumlahSimpul; i++) {
      int keluar = 0, masuk = 0;
      for (int j = 0; j < jumlahSimpul; j++) {
        keluar += matriksAdj[i][j];
        masuk += matriksAdj[j][i];
      }
      int selisih = keluar - masuk;
      if (selisih == 1)
        plus++;
      else if (selisih == -1)
        minus++;
      else if (selisih != 0)
        lain++;
    }

    if (lain == 0 && plus == 0 && minus == 0)
      cout << "Graf Euler" << endl;
    else if (lain == 0 && plus == 1 && minus == 1)
      cout << "Graf Semi Euler" << endl;
    else
      cout << "Bukan Graf Euler atau Semi Euler" << endl;
  }
}

void bacaGraf(int jenisGraf, int &jumlahSimpul,
              int matriksAdj[][MAX_VERTICES]) {
  while (true) {
    cout << "Input jumlahSimpul (jumlah simpul, 1-10): ";
    if (!(cin >> jumlahSimpul)) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Jumlah simpul tidak valid" << endl;
      continue;
    }
    cin.ignore(1000, '\n');
    if (jumlahSimpul < 1 || jumlahSimpul > MAX_VERTICES) {
      cout << "Jumlah simpul tidak valid" << endl;
      continue;
    }
    break;
  }

  while (true) {
    cout << "\nADJACENCY MATRIX\n" << BORDER << endl;
    cout << "M = matrix\n" << endl;
    cout << "Isi jumlah sisi dari simpul baris ke simpul kolom." << endl;
    cout << "Diagonal = loop; nilai lebih dari 1 = sisi ganda." << endl;

    bool barisTerakhirGagal = false;
    for (int i = 0; i < jumlahSimpul; i++) {
      cout << "\nBaris " << i + 1 << ':' << endl;
      for (int j = 0; j < jumlahSimpul; j++) {
        cout << "  M[" << i + 1 << "][" << j + 1 << "] = ";
        if (!(cin >> matriksAdj[i][j])) {
          cin.clear();
          cin.ignore(1000, '\n');
          matriksAdj[i][j] = -1; // dipastikan ditolak cekMatriks
          barisTerakhirGagal = true;
        } else {
          barisTerakhirGagal = false;
        }
      }
    }
    if (!barisTerakhirGagal) // kalau sel terakhir gagal, baris sudah habis dikonsumsi
      cin.ignore(1000, '\n');

    if (!cekMatriks(jenisGraf, jumlahSimpul, matriksAdj))
      continue;
    break;
  }

  cout << "\nADJACENCY MATRIX\n" << BORDER << endl;
  cout << setw(5) << "";
  for (int j = 0; j < jumlahSimpul; j++)
    cout << setw(4) << j + 1;
  cout << "\n" << string(5 + 4 * jumlahSimpul, '-') << endl;
  for (int i = 0; i < jumlahSimpul; i++) {
    cout << setw(3) << i + 1 << " |";
    for (int j = 0; j < jumlahSimpul; j++)
      cout << setw(4) << matriksAdj[i][j];
    cout << endl;
  }
}

void grafTeratur() {
  cout << "\nSOLVER 1 - GRAF TERATUR\n" << BORDER << endl;
  int jumlahSimpul, derajatSimpul;
  while (true) {
    cout << "Input jumlahSimpul (jumlah simpul): ";
    while (!(cin >> jumlahSimpul)) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Input harus berupa angka." << endl
           << "Input jumlahSimpul (jumlah simpul): ";
    }
    cout << "Input derajatSimpul (derajat tiap simpul): ";
    while (!(cin >> derajatSimpul)) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Input harus berupa angka." << endl
           << "Input derajatSimpul (derajat tiap simpul): ";
    }
    cin.ignore(1000, '\n');
    if (jumlahSimpul < 1 || derajatSimpul < 0) {
      cout << "Nilai jumlahSimpul atau derajatSimpul tidak valid" << endl;
      continue;
    }
    break;
  }

  const int jumlahDerajat = jumlahSimpul * derajatSimpul;
  cout << "\njumlahDerajat = jumlahSimpul * derajatSimpul = "
       << jumlahSimpul << " * " << derajatSimpul << " = " << jumlahDerajat
       << endl;
  if (jumlahDerajat % 2 != 0) {
    cout << "Tidak dapat digambar, karena jumlah derajat semua "
            "simpulnya ganjil"
         << endl;
  } else if (derajatSimpul > jumlahSimpul - 1) {
    cout << "Tidak dapat digambar, karena derajat melebihi jumlah "
            "simpul lain"
         << endl;
  } else {
    const int jumlahSisi = (jumlahSimpul * derajatSimpul) / 2;
    cout << "jumlahSisi = (jumlahSimpul * derajatSimpul) / 2 = "
         << jumlahSisi << endl;
    cout << "Dapat digambar, jumlah sisi = " << jumlahSisi << endl;
  }
}

void derajatSama() {
  cout << "\nSOLVER 2 - GRAF BERDERAJAT SAMA\n" << BORDER << endl;
  int jumlahSisi, derajatSimpul;
  while (true) {
    cout << "Input jumlahSisi (jumlah sisi): ";
    while (!(cin >> jumlahSisi)) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Input harus berupa angka." << endl
           << "Input jumlahSisi (jumlah sisi): ";
    }
    cout << "Input derajatSimpul (derajat tiap simpul): ";
    while (!(cin >> derajatSimpul)) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Input harus berupa angka." << endl
           << "Input derajatSimpul (derajat tiap simpul): ";
    }
    cin.ignore(1000, '\n');
    if (jumlahSisi < 0 || derajatSimpul <= 0) {
      cout << "Nilai jumlahSisi atau derajatSimpul tidak valid" << endl;
      continue;
    }
    break;
  }

  const int jumlahDerajat = 2 * jumlahSisi;
  cout << "\njumlahDerajat = 2 * jumlahSisi = 2 * " << jumlahSisi << " = "
       << jumlahDerajat << endl;
  if (jumlahDerajat % derajatSimpul == 0) {
    const int jumlahSimpul = jumlahDerajat / derajatSimpul;
    cout << "jumlahSimpul = jumlahDerajat / derajatSimpul = "
         << jumlahDerajat << " / " << derajatSimpul << " = " << jumlahSimpul
         << endl;
    cout << "Jumlah simpul graf = " << jumlahSimpul << endl;
  } else {
    cout << "Graf tidak dapat dibentuk, karena jumlah simpul bukan "
            "bilangan bulat"
         << endl;
  }
}

void cekEulerAtauHamilton() {
  cout << "\nSOLVER 3 - EULER DAN HAMILTON\n" << BORDER << endl;
  int jenisGraf;
  while (true) {
    cout << "Input jenisGraf (1 = tidak berarah, 2 = berarah): ";
    if (!(cin >> jenisGraf)) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Input harus berupa angka." << endl;
      continue;
    }
    cin.ignore(1000, '\n');
    if (jenisGraf == 1 || jenisGraf == 2)
      break;
    cout << "Jenis graf tidak valid" << endl;
  }

  int jumlahSimpul = 0;
  int matriksAdj[MAX_VERTICES][MAX_VERTICES] = {};
  bacaGraf(jenisGraf, jumlahSimpul, matriksAdj);
  cekEuler(jenisGraf, jumlahSimpul, matriksAdj);

  bool adaSiklus = false;
  bool visited[MAX_VERTICES] = {};
  if (jumlahSimpul >= 3) {
    resetVisited(jumlahSimpul, visited);
    visited[0] = true;
    adaSiklus = cariSiklus(0, 0, 1, jumlahSimpul, matriksAdj, visited);
  }

  if (adaSiklus) {
    cout << "Graf Hamilton" << endl;
  } else {
    bool adaLintasan = false;
    for (int i = 0; i < jumlahSimpul && !adaLintasan; i++) {
      resetVisited(jumlahSimpul, visited);
      visited[i] = true;
      if (cariLintasan(i, 1, jumlahSimpul, matriksAdj, visited))
        adaLintasan = true;
    }

    if (adaLintasan)
      cout << "Graf Semi Hamilton" << endl;
    else
      cout << "Bukan Graf Hamilton atau Semi Hamilton" << endl;
  }
}

void cekDfsAtauBfs() {
  cout << "\nSOLVER 4 - DFS DAN BFS\n" << BORDER << endl;
  int jumlahSimpul = 0;
  int matriksAdj[MAX_VERTICES][MAX_VERTICES] = {};
  bacaGraf(1, jumlahSimpul, matriksAdj);

  int simpulAwal;
  while (true) {
    cout << "Input simpulAwal (1 sampai " << jumlahSimpul << "): ";
    if (!(cin >> simpulAwal)) {
      cin.clear();
      cin.ignore(1000, '\n');
      simpulAwal = 0;
    } else {
      cin.ignore(1000, '\n');
    }
    if (simpulAwal >= 1 && simpulAwal <= jumlahSimpul)
      break;
    cout << "Simpul awal tidak valid" << endl;
  }
  --simpulAwal;

  bool visited[MAX_VERTICES] = {};
  cout << "\nDFS: ";
  dfs(simpulAwal, jumlahSimpul, matriksAdj, visited);
  cout << endl;

  resetVisited(jumlahSimpul, visited);
  cout << "BFS: ";
  bfs(simpulAwal, jumlahSimpul, matriksAdj, visited);
  cout << endl;
}

void cekParitasDanHavelHakimi() {
  cout << "\nSOLVER 5 - PARITAS DAN HAVEL-HAKIMI\n" << BORDER << endl;
  int jumlahSimpul;
  while (true) {
    cout << "Input jumlahSimpul (1-10): ";
    if (!(cin >> jumlahSimpul)) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Jumlah simpul tidak valid" << endl;
      continue;
    }
    cin.ignore(1000, '\n');
    if (jumlahSimpul >= 1 && jumlahSimpul <= MAX_VERTICES)
      break;
    cout << "Jumlah simpul tidak valid" << endl;
  }

  int barisanDerajat[MAX_VERTICES] = {};
  int jumlahDerajat = 0;
  while (true) {
    bool derajatValid = true;
    bool barisGagal = false;
    jumlahDerajat = 0;
    cout << "\nInput derajat tiap simpul:" << endl;
    for (int i = 0; i < jumlahSimpul; i++) {
      cout << "  barisanDerajat[" << i + 1 << "] = ";
      if (!(cin >> barisanDerajat[i])) {
        cin.clear();
        cin.ignore(1000, '\n');
        barisanDerajat[i] = -1;
        barisGagal = true;
      }
      if (barisanDerajat[i] < 0) {
        derajatValid = false;
        cout << "Nilai derajat tidak valid" << endl;
        break;
      }
      jumlahDerajat += barisanDerajat[i];
    }
    if (derajatValid) {
      cin.ignore(1000, '\n');
      break;
    }
    if (!barisGagal) // kalau baca gagal, baris sudah habis dikonsumsi
      cin.ignore(1000, '\n');
  }

  cout << "\njumlahDerajat = " << jumlahDerajat << endl;

  if (jumlahDerajat % 2 != 0) {
    cout << "Tidak dapat digambar, karena jumlah derajat semua "
            "simpulnya ganjil"
         << endl;
  } else {
    bool bisaDigambar = true;

    while (true) {
      // urutkan barisanDerajat dari besar ke kecil
      for (int i = 0; i < jumlahSimpul; i++)
        for (int j = i + 1; j < jumlahSimpul; j++)
          if (barisanDerajat[j] > barisanDerajat[i]) {
            int tukar = barisanDerajat[i];
            barisanDerajat[i] = barisanDerajat[j];
            barisanDerajat[j] = tukar;
          }

      cout << "Barisan:";
      for (int i = 0; i < jumlahSimpul; i++)
        cout << " " << barisanDerajat[i];
      cout << endl;

      if (jumlahSimpul == 0 || barisanDerajat[0] == 0)
        break;

      int derajatTerbesar = barisanDerajat[0];
      for (int i = 0; i < jumlahSimpul - 1; i++)
        barisanDerajat[i] = barisanDerajat[i + 1];
      jumlahSimpul--;

      if (derajatTerbesar > jumlahSimpul) {
        bisaDigambar = false;
        cout << "Tidak dapat digambar sebagai graf sederhana, karena "
                "derajat melebihi jumlah simpul lain"
             << endl;
        break;
      }

      bool adaNegatif = false;
      for (int i = 0; i < derajatTerbesar; i++) {
        barisanDerajat[i]--;
        if (barisanDerajat[i] < 0)
          adaNegatif = true;
      }
      if (adaNegatif) {
        bisaDigambar = false;
        cout << "Tidak dapat digambar sebagai graf sederhana, karena "
                "derajat melebihi jumlah simpul lain"
             << endl;
        break;
      }
    }

    if (bisaDigambar)
      cout << "Dapat digambar sebagai graf sederhana" << endl;
  }
}

int main() {
  while (true) {
    cout << "\nINPUT SOAL\n" << BORDER << endl;
    cout << "Paste teks soal, akhiri dengan baris kosong:" << endl;
    string line;
    while (getline(cin, line)) {
      if (line.find_first_not_of(" \t") == string::npos)
        break;
    }

    cout << "\nPilih subab:" << endl;
    cout << "  1. Graf Teratur" << endl;
    cout << "  2. Graf Berderajat Sama" << endl;
    cout << "  3. Euler dan Hamilton" << endl;
    cout << "  4. DFS dan BFS" << endl;
    cout << "  5. Paritas dan Havel-Hakimi" << endl;
    cout << "\nInput subab (1 sampai 5): ";
    int subab;
    if (!(cin >> subab)) {
      cin.clear();
      cin.ignore(1000, '\n');
      subab = 0;
    } else {
      cin.ignore(1000, '\n');
    }

    if (subab == 1)
      grafTeratur();
    else if (subab == 2)
      derajatSama();
    else if (subab == 3)
      cekEulerAtauHamilton();
    else if (subab == 4)
      cekDfsAtauBfs();
    else if (subab == 5)
      cekParitasDanHavelHakimi();
    else {
      cout << "Subab tidak tersedia" << endl;
      continue;
    }
    break;
  }
  return 0;
}
