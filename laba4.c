#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>

float vvoda(){
    float a;
    scanf("%f",&a);
    return a;
}

float shag(float a,float b){
    int flag;
    float sag,dl;

    SetConsoleOutputCP(CP_UTF8);

    flag = 1;
    dl = b - a;
    system("cls");
    do{
        printf("Введите шаг интегрирования\n");
        scanf("%f",&sag);
        system("cls");
        if(fmod(dl,sag) == 0 && sag < dl && sag > 0){
            flag = 1;
            if(sag == (int)sag){
                printf("Шаг интегрирования = %d",(int)sag);
                while(getchar() != '\n');
                getchar();
            } else{
                printf("Шаг интегрирования = %.3f",sag);
                while(getchar() != '\n');
                getchar();
            }
        } else{
            printf("Вы ввели неправильный шаг, попробуйте ввести снова\n");
            flag = 0;
        }
    } while(flag != 1);
    return sag;
}

float raschet(float a,float b,float sag,int k){
    float sred = 0;
    float a1;
    a1 = a;

    for(int i = 0;i < k;i ++){
        float x,y,pl;
        float g = -2.1394181954;
        pl = 0;
        x = a1 + sag / 2;
        if(x > g){
            y = 2 * x * x * x + 2 * x * x + 4 * x + 19;
            pl = sag * y;
            sred = sred + pl;
        }
        a1 = a1 + sag;
    }
    return sred;
}

void punkt(int flag1,int flag2,int flag3,int *flag4){
    if(flag1 == 1){
        system("cls");
        printf("Введите сначала границы");
        getchar();
        system("cls");
    } else if(flag1 == 0 && flag2 == 1){
        system("cls");
        printf("Введите сначала шаг интегрирования");
        getchar();
        system("cls");
    } else if(flag1 == 0 && flag2 == 0 && flag3 == 1){
        system("cls");
        printf("Проведите сначала расчёт");
        getchar();
        system("cls");
    } else if(flag1 == 0 && flag2 == 0 && flag3 == 0 && *flag4 == 1){
        *flag4 = 2;
    }
}

float pogreshnost(float sred1,float sred2,float sred3){
    float absolut1,absolut2;
    absolut1 = fabsf(sred2 - sred1)/3.0;
    absolut2 = fabsf(sred3 - sred2)/3.0;
    return absolut2;
}

float otn_pogr(float absolut, float sred){
    float ut,otn;
    ut = sred + absolut;
    otn = (absolut/fabsf(ut)) * 100.0;
    return otn;
} 

int main(){
    int ch,a1,b1,flag,flag1,flag2,flag3,flag4,k,sf;
    float a,b,sag,dl,s,s1,s2,s3,absolut,otn;

    SetConsoleOutputCP(CP_UTF8);

    system("cls");
    flag = 1;
    flag1 = flag2 = flag3 = flag4 = 1;
    do{
        printf("1.Границы a и b\n");
        printf("2.Шаг интегрирования, количество шагов\n");
        printf("3.расчёт площади фигуры\n");
        printf("4.Абсолютная и относительная погрешность\n");
        printf("5.Выход из программы\n");

        scanf("%d",&ch);
        while(getchar() != '\n');

        switch(ch){
            case 1:
                if(flag1 == 1){
                    do{
                        system("cls");
                        if(flag == 1){
                            printf("Вы выбрали 1\n");
                        } else{
                            printf("Введите число заново\n");
                        }
                        printf("a = ");
                        a = vvoda();
                        printf("b = ");
                        b = vvoda();
                        if(a >= b){
                            flag = 0;
                            system("cls");
                        } else{
                            flag = 1;
                            system("cls");
                        }
                    } while(flag != 1);
                    flag1 = 0;
                    break;
                } else{
                    system("cls");
                    printf("Вы уже вводили a и b\n");
                    if(a == (int)a && b == (int)b){
                        printf("a = %d,b = %d",(int)a,(int)b);
                    }else if(a == (int)a && b != (int)b){
                        printf("a = %d,b = %f",(int)a,b);
                    } else if(a != (int)a && b == (int)b){
                        printf("a = %f,b = %d",a,(int)b);
                    } else {
                        printf("a = %f,b = %f",a,b);
                    }
                    getchar();
                    system("cls");
                    break;
                }
            case 2:
                if(flag2 == 1 && flag1 == 0){
                    sag = shag(a,b);
                    flag2 = 0;
                    dl = b - a;
                    k = dl/sag;
                    printf("Количество шагов = %d\n",k);
                    getchar();
                    system("cls");
                } else if(flag1 == 1 && flag2 == 1){
                    system("cls");
                    printf("Введите сначала границы a и b");
                    getchar();
                    system("cls");
                } else if(flag2 == 0){
                    system("cls");
                    printf("Вы уже ввели шаг\n");
                    getchar();
                    system("cls");
                }
                break;
            case 3:
                if(flag1 == 1 && flag2 == 1){
                    system("cls");
                    printf("Введите сначала предыдущие пункты");
                    getchar();
                    system("cls");
                } else if(flag1 == 0 && flag2 == 1){
                    system("cls");
                    printf("Введите сначала шаг");
                    getchar();
                    system("cls");
                } else if(flag1 == 0 && flag2 == 0 && flag3 == 1){
                    s = raschet(a,b,sag,k);
                    if((int)s == s){
                        sf = (int)s;
                        system("cls");
                        printf("Площадь фигуры = %d",sf);
                        getchar();
                        system("cls");
                    } else{
                        system("cls");
                        printf("Площадь фигуры = %.3f",s);
                        getchar();
                        system("cls");
                    }
                    flag3 = 0;
                } else if(flag3 == 0){
                    system("cls");
                    printf("Вы уже проводили расчёт интеграла");
                    getchar();
                    system("cls");
                }
                break;
            case 4:
                punkt(flag1,flag2,flag3,&flag4);
                if(flag4 == 2){
                    s1 = s;
                    s2 = raschet(a,b,sag/2,k * 2);
                    s3 = raschet(a,b,sag/4,k * 4);
                    absolut = pogreshnost(s1,s2,s3);
                    otn = otn_pogr(absolut,s3);
                    system("cls");
                    printf("Абсолютная погрешность: ≈ ±%.2f\n",absolut);
                    printf("Относительная погрешность: ≈ ±%.4f%%\n",otn);
                    getchar();
                    system("cls");
                    flag4 = 0;
                } else if(flag4 == 0){
                    system("cls");
                    printf("Вы уже расчитывали погрешность\n");
                    printf("Абсолютная погрешность: ≈ ±%.2f\n",absolut);
                    printf("Относительная погрешность: ≈ ±%.4f%%\n",otn);
                    getchar();
                    system("cls");
                }
                break;
            case 5:
                system("cls");
                printf("Выход");
                break;
            default:
                system("cls");
                printf("Выберите нормальную цифру");
                getchar();
                break;
        }

    } while(ch != 5);
    return 0;
}
