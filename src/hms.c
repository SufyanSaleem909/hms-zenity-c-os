#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define DATA_FILE "medicines.txt"
#define SALES_FILE "sales.txt"

int is_digits(const char *str) {
    for (int i = 0; str[i]; i++)
        if (!isdigit(str[i])) return 0;
    return 1;
}

int is_alpha_space(const char *str) {
    for (int i = 0; str[i]; i++)
        if (!isalpha(str[i]) && str[i] != ' ') return 0;
    return 1;
}

int is_valid_date(const char *date_str) {
    struct tm tm_input = {0};
    if (!strptime(date_str, "%Y-%m-%d", &tm_input)) return 0;
    time_t input_time = mktime(&tm_input);

    time_t now = time(NULL);
    struct tm *today = localtime(&now);
    today->tm_hour = today->tm_min = today->tm_sec = 0;
    time_t today_time = mktime(today);

    return difftime(input_time, today_time) >= 0;
}

void show_info(const char *msg) {
    char cmd[512];
    snprintf(cmd, sizeof(cmd), "zenity --info --text=\"%s\" --width=600 --height=700", msg);
    system(cmd);
}

int login() {
    system("zenity --entry --title='Login' --text='Enter username:' --width=600 --height=700 > uname.txt");
    system("zenity --entry --hide-text --title='Login' --text='Enter password:' --width=600 --height=700 > pword.txt");

    FILE *u = fopen("uname.txt", "r");
    FILE *p = fopen("pword.txt", "r");
    char user[50], pass[50];

    fgets(user, sizeof(user), u);
    fgets(pass, sizeof(pass), p);
    user[strcspn(user, "\n")] = 0;
    pass[strcspn(pass, "\n")] = 0;

    fclose(u); fclose(p);
    remove("uname.txt"); remove("pword.txt");

    if (strcmp(user, "admin") == 0 && strcmp(pass, "1234") == 0) {
        return 1;
    } else {
        show_info("Login failed!");
        return 0;
    }
}

void add_medicine() {
    system("zenity --entry --title='Add Medicine' --text='Enter ID (numeric):' > temp1.txt");
    system("zenity --entry --title='Add Medicine' --text='Enter Name (alphabetic):' > temp2.txt");
    system("zenity --entry --title='Add Medicine' --text='Enter Quantity (positive number):' > temp3.txt");
    system("zenity --entry --title='Add Medicine' --text='Enter Price (e.g. 12.50):' > temp4.txt");
    system("zenity --entry --title='Add Medicine' --text='Enter Expiry Date (YYYY-MM-DD):' > temp5.txt");

    FILE *f1 = fopen("temp1.txt", "r");
    FILE *f2 = fopen("temp2.txt", "r");
    FILE *f3 = fopen("temp3.txt", "r");
    FILE *f4 = fopen("temp4.txt", "r");
    FILE *f5 = fopen("temp5.txt", "r");

    char id[10], name[100], qty[10], price[10], expiry[20];
    fgets(id, sizeof(id), f1);
    fgets(name, sizeof(name), f2);
    fgets(qty, sizeof(qty), f3);
    fgets(price, sizeof(price), f4);
    fgets(expiry, sizeof(expiry), f5);

    fclose(f1); fclose(f2); fclose(f3); fclose(f4); fclose(f5);
    remove("temp1.txt"); remove("temp2.txt"); remove("temp3.txt");
    remove("temp4.txt"); remove("temp5.txt");

    id[strcspn(id, "\n")] = 0;
    name[strcspn(name, "\n")] = 0;
    qty[strcspn(qty, "\n")] = 0;
    price[strcspn(price, "\n")] = 0;
    expiry[strcspn(expiry, "\n")] = 0;

    if (!is_digits(id)) {
        show_info("Invalid ID! Must be numeric.");
        return;
    }
    if (!is_alpha_space(name)) {
        show_info("Invalid name! Use only letters and spaces.");
        return;
    }
    if (!is_digits(qty) || atoi(qty) <= 0) {
        show_info("Invalid quantity! Must be a positive number.");
        return;
    }
    if (atof(price) <= 0) {
        show_info("Invalid price! Must be a positive number.");
        return;
    }
    if (!is_valid_date(expiry)) {
        show_info("Invalid expiry date! Must not be in the past.");
        return;
    }

    FILE *fp = fopen(DATA_FILE, "a");
    fprintf(fp, "%s|%s|%s|%s|%s\n", id, name, qty, price, expiry);
    fclose(fp);
    show_info("Medicine added successfully!");
}

void remove_medicine() {
    system("zenity --entry --title='Remove Medicine' --text='Enter Medicine ID to remove:' > del.txt");
    FILE *fp = fopen("del.txt", "r");
    char del_id[50];
    fgets(del_id, sizeof(del_id), fp);
    fclose(fp);
    remove("del.txt");
    del_id[strcspn(del_id, "\n")] = 0;

    if (!is_digits(del_id)) {
        show_info("Invalid ID! Must be numeric.");
        return;
    }

    FILE *in = fopen(DATA_FILE, "r");
    FILE *out = fopen("temp.txt", "w");
    char line[256];
    int found = 0;

    while (fgets(line, sizeof(line), in)) {
        char id[10];
        sscanf(line, "%[^|]", id);
        if (strcmp(id, del_id) != 0) {
            fputs(line, out);
        } else {
            found = 1;
        }
    }

    fclose(in); fclose(out);
    rename("temp.txt", DATA_FILE);

    if (found)
        show_info("Medicine removed successfully!");
    else
        show_info("Medicine ID not found!");
}

void view_sorted_medicines() {
    FILE *in = fopen("medicines.txt", "r");
    FILE *out = fopen("sorted.txt", "w");

    typedef struct {
        char id[10], name[100], qty[10], price[10], expiry[20];
    } Medicine;

    Medicine meds[100];
    int count = 0;
    char line[256];
    while (fgets(line, sizeof(line), in)) {
        sscanf(line, "%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]",
               meds[count].id, meds[count].name, meds[count].qty,
               meds[count].price, meds[count].expiry);
        count++;
    }
    fclose(in);

    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(meds[i].name, meds[j].name) > 0) {
                Medicine temp = meds[i];
                meds[i] = meds[j];
                meds[j] = temp;
            }
        }
    }

    fprintf(out, "%-10s %-20s %-10s %-10s %-15s\n", "ID", "Name", "Quantity", "Price", "Expiry Date");
    fprintf(out, "---------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        fprintf(out, "%-10s %-20s %-10s %-10s %-15s\n",
                meds[i].id, meds[i].name, meds[i].qty, meds[i].price, meds[i].expiry);
    }

    fclose(out);
    system("zenity --text-info --title='Sorted Medicines' --filename=sorted.txt --width=600 --height=700");
    remove("sorted.txt");
}

void search_medicine() {
    system("zenity --entry --title='Search' --text='Enter name to search:' > search.txt");
    FILE *s = fopen("search.txt", "r");
    char search[100], line[256];

    fgets(search, sizeof(search), s);
    fclose(s);
    remove("search.txt");
    search[strcspn(search, "\n")] = 0;

    if (!is_alpha_space(search)) {
        show_info("Invalid search term! Enter only letters.");
        return;
    }

    FILE *in = fopen(DATA_FILE, "r");
    FILE *out = fopen("result.txt", "w");

    fprintf(out, "%-10s %-20s %-10s %-10s %-15s\n", "ID", "Name", "Qty", "Price", "Expiry");
    fprintf(out, "---------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), in)) {
        if (strstr(line, search)) {
            char id[10], name[100], qty[10], price[10], expiry[20];
            sscanf(line, "%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]", id, name, qty, price, expiry);
            fprintf(out, "%-10s %-20s %-10s %-10s %-15s\n", id, name, qty, price, expiry);
        }
    }
    fclose(in); fclose(out);

    system("zenity --text-info --title='Search Result' --filename=result.txt --width=600 --height=700");
    remove("result.txt");
}

void billing_system() {
    char name[100], qty_str[10];
    system("zenity --entry --title='Billing' --text='Enter Medicine Name:' > billname.txt");
    system("zenity --entry --title='Billing' --text='Enter Quantity:' > billqty.txt");

    FILE *bn = fopen("billname.txt", "r");
    FILE *bq = fopen("billqty.txt", "r");
    fgets(name, sizeof(name), bn);
    fgets(qty_str, sizeof(qty_str), bq);
    fclose(bn); fclose(bq);
    remove("billname.txt"); remove("billqty.txt");

    name[strcspn(name, "\n")] = 0;
    qty_str[strcspn(qty_str, "\n")] = 0;

    if (!is_alpha_space(name)) {
        show_info("Invalid name! Use only letters and spaces.");
        return;
    }
    if (!is_digits(qty_str) || atoi(qty_str) <= 0) {
        show_info("Invalid quantity! Must be a positive number.");
        return;
    }

    int bill_qty = atoi(qty_str);
    char line[256], msg[256];
    int found = 0;

    FILE *fp = fopen("medicines.txt", "r");
    FILE *temp_fp = fopen("temp.txt", "w");
    FILE *sales = fopen(SALES_FILE, "a");

    while (fgets(line, sizeof(line), fp)) {
        char id[10], med[100], qty[10], price[10], expiry[20];
        sscanf(line, "%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]", id, med, qty, price, expiry);

        if (strcmp(med, name) == 0) {
            int current_qty = atoi(qty);
            float med_price = atof(price);

            if (current_qty >= bill_qty) {
                found = 1;
                current_qty -= bill_qty;
                float total = bill_qty * med_price;

                fprintf(temp_fp, "%s|%s|%d|%.2f|%s\n", id, med, current_qty, med_price, expiry);

                system("date +\"%Y-%m-%d %H:%M:%S\" > datetime.txt");
                FILE *dt = fopen("datetime.txt", "r");
                char datetime[100];
                fgets(datetime, sizeof(datetime), dt);
                fclose(dt);
                remove("datetime.txt");
                datetime[strcspn(datetime, "\n")] = 0;

                fprintf(sales, "%s|%d|%.2f|%s\n", name, bill_qty, total, datetime);
                snprintf(msg, sizeof(msg), "Total: Rs %.2f", total);
                show_info(msg);
            } else {
                show_info("Not enough stock!");
                fprintf(temp_fp, "%s", line);
            }
        } else {
            fprintf(temp_fp, "%s", line);
        }
    }

    fclose(fp); fclose(temp_fp); fclose(sales);
    rename("temp.txt", "medicines.txt");

    if (!found) show_info("Medicine not found!");
}

void low_stock_alert() {
    FILE *fp = fopen("medicines.txt", "r");
    FILE *out = fopen("lowstock.txt", "w");
    char line[256];

    fprintf(out, "%-10s %-20s %-10s %-10s %-15s\n", "ID", "Name", "Qty", "Price", "Expiry");
    fprintf(out, "---------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), fp)) {
        char id[10], name[100], qty[10], price[10], expiry[20];
        sscanf(line, "%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]", id, name, qty, price, expiry);
        if (atoi(qty) <= 5) {
            fprintf(out, "%-10s %-20s %-10s %-10s %-15s\n", id, name, qty, price, expiry);
        }
    }
    fclose(fp); fclose(out);
    system("zenity --text-info --title='Low Stock (<=5)' --filename=lowstock.txt --width=600 --height=700");
    remove("lowstock.txt");
}

void menu() {
    while (1) {
        FILE *choice = popen("zenity --list --title='Medical Store Menu' "
            "--column=Options "
            "\"Add Medicine\" "
            "\"Remove Medicine\" "
            "\"View Medicines (Sorted)\" "
            "\"Search Medicine\" "
            "\"Billing\" "
            "\"Low Stock Alert\" "
            "\"Exit\" --height=600 --width=700", "r");

        char option[100];
        if (fgets(option, sizeof(option), choice)) {
            option[strcspn(option, "\n")] = 0;
            if (strcmp(option, "Add Medicine") == 0) add_medicine();
            else if (strcmp(option, "Remove Medicine") == 0) remove_medicine();
            else if (strcmp(option, "View Medicines (Sorted)") == 0) view_sorted_medicines();
            else if (strcmp(option, "Search Medicine") == 0) search_medicine();
            else if (strcmp(option, "Billing") == 0) billing_system();
            else if (strcmp(option, "Low Stock Alert") == 0) low_stock_alert();
            else if (strcmp(option, "Exit") == 0) break;
        }
        pclose(choice);
    }
}

int main() {
    if (login()) {
        menu();
    }
    return 0;
}