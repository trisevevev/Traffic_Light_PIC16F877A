// ==========================================
// DE TAI: DEN GIAO THONG NGA TU
// Vi dieu khien: PIC16F877A
// Phan mem: MikroC PRO for PIC
// ==========================================

// Trang thai cac den
// PORTC: Bac (RC0: Xanh, RC1: Vang, RC2: Do)
//        Dong (RC3: Xanh, RC4: Vang, RC5: Do)
// PORTD: Tay (RD0: Xanh, RD1: Vang, RD2: Do)
//        Nam (RD3: Xanh, RD4: Vang, RD5: Do)

// Tat ca den do
void tat_ca_den_do() {
    PORTC = 0b00100100;  // RC2 (Bac do), RC5 (Dong do)
    PORTD = 0b00100100;  // RD2 (Tay do), RD5 (Nam do)
}

// Bac va Nam xanh, Dong va Tay do
void pha_1() {
    PORTC = 0b00100001;  // Bac xanh (RC0), Dong do (RC5)
    PORTD = 0b00001100;  // Tay do (RD2), Nam xanh (RD3)
}

// Bac va Nam vang, Dong va Tay do
void pha_2() {
    PORTC = 0b00100010;  // Bac vang (RC1), Dong do (RC5)
    PORTD = 0b00010100;  // Tay do (RD2), Nam vang (RD4)
}

// Dong va Tay xanh, Bac va Nam do
void pha_3() {
    PORTC = 0b00001100;  // Dong xanh (RC3), Bac do (RC2)
    PORTD = 0b00100001;  // Tay xanh (RD0), Nam do (RD5)
}

// Dong va Tay vang, Bac va Nam do
void pha_4() {
    PORTC = 0b00010100;  // Dong vang (RC4), Bac do (RC2)
    PORTD = 0b00100010;  // Tay vang (RD1), Nam do (RD5)
}

// Xu ly nut STOP ALL (RD6 - tich cuc muc cao)
void kiem_tra_stop() {
    if (PORTD.F6 == 1) {
        tat_ca_den_do();

        while (PORTD.F6 == 1) {
            Delay_ms(10);
        }

        Delay_ms(30);
    }
}

// Cho co kiem tra STOP ALL (RD6) va MANUAL (RD7)
// Tra ve 1 neu nguoi dung nhan MANUAL
unsigned short cho_tu_dong(unsigned int thoigian) {
    unsigned int i;

    for (i = 0; i < thoigian / 10; i++) {
        kiem_tra_stop();

        if (PORTD.F7 == 1) {
            Delay_ms(30);

            if (PORTD.F7 == 1) {
                while (PORTD.F7 == 1) {
                    kiem_tra_stop();
                    Delay_ms(10);
                }

                Delay_ms(30);
                return 1;
            }
        }

        Delay_ms(10);
    }

    return 0;
}

// Che do dieu khien thu cong (nhan MANUAL de chuyen pha tiep theo)
void che_do_thu_cong(unsigned short *pha) {
    unsigned short da_nhan = 0;

    while (1) {
        kiem_tra_stop();

        // Nhan MANUAL de chuyen sang pha tiep theo
        if (PORTD.F7 == 1 && da_nhan == 0) {
            Delay_ms(30);

            if (PORTD.F7 == 1) {
                *pha = (*pha + 1) % 4;

                if (*pha == 0) pha_1();
                if (*pha == 1) pha_2();
                if (*pha == 2) pha_3();
                if (*pha == 3) pha_4();

                da_nhan = 1;
            }
        }

        if (PORTD.F7 == 0) {
            da_nhan = 0;
        }

        Delay_ms(10);
    }
}

void main() {
    unsigned short pha = 0;

    // Tat cac chuc nang analog
    ADCON1 = 0x06;

    // Cau hinh ngo vao / ngo ra
    TRISC = 0xC0;  // RC0-RC5 output
    TRISD = 0xC0;  // RD0-RD5 output, RD6-RD7 input

    // Khoi tao trang thai
    PORTC = 0;
    PORTD = 0;

    tat_ca_den_do();
    Delay_ms(2000);

    while (1) {
        // PHA 1: Bac va Nam xanh
        pha = 0;
        pha_1();

        if (cho_tu_dong(5000)) {
            che_do_thu_cong(&pha);
        }

        // PHA 2: Bac va Nam vang
        pha = 1;
        pha_2();

        if (cho_tu_dong(2000)) {
            che_do_thu_cong(&pha);
        }

        // PHA CHUYEN TIEP: Tat ca den do
        tat_ca_den_do();
        if (cho_tu_dong(1000)) {
            che_do_thu_cong(&pha);
        }

        // PHA 3: Dong va Tay xanh
        pha = 2;
        pha_3();

        if (cho_tu_dong(5000)) {
            che_do_thu_cong(&pha);
        }

        // PHA 4: Dong va Tay vang
        pha = 3;
        pha_4();

        if (cho_tu_dong(2000)) {
            che_do_thu_cong(&pha);
        }

        // Tat ca den do truoc khi doi huong
        tat_ca_den_do();
        if (cho_tu_dong(1000)) {
            che_do_thu_cong(&pha);
        }
    }
}
