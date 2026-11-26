#include <stdio.h>

int main(void)
{
    const char public_status[] = "Tien do: 100%%";
    const char synthetic_internal[] = "TEST-DATA";

    puts("Mo phong voi du lieu gia lap:");
    printf("Kenh cong khai: %s\n", public_status);
    printf("Du lieu noi bo minh hoa: %zu byte\n",
           sizeof synthetic_internal - 1);
    puts("Lo thong tin: du lieu noi bo den kenh nguoi khac doc duoc.");
    return 0;
}
