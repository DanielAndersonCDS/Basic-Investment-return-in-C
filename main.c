#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

typedef struct{
    char Date[105];
    char Asset[105];
    char MonthlyReturn[105];
    float actualMonthlyReturn;
    
} QuantVars;
void classifyRisk(float std){
    if (std < 2) {
    printf("Low Risk\n");// Low Risk
}
else if (std < 5) {
    printf("Moderate Risk\n");// Moderate Risk
}
else {
    printf("High Risk\n");// High Risk
}
}


int main(){
    FILE *fp=fopen("sample_investment_returns.csv","r");
    if (fp == NULL) {
    printf("Could not open file.\n");
    return 1;
}

    float sumEquity = 0;
float sumBond = 0;
float sumGold = 0;

int countEquity = 0;
int countBond = 0;
int countGold = 0;

float avgEquity;
float avgBond;
float avgGold;
    QuantVars quant[108];
    char line[200];//something about the word idk how to get it though
    int i=0;
     fgets(line, sizeof(line), fp);
    while (fgets(line, sizeof(line), fp) != NULL) {
       
        int j=0;
    // Process each line
    
        char *token = strtok(line, ",");
        //strcpy(quant[i].token,token);//storing
      
    while (token != NULL) {
        
        printf("Token: %s\n", token);
        
        
        j++;
        if (j==1){
            strcpy(quant[i].Date,token);
           
        }else if (j==2){
            strcpy(quant[i].Asset,token);
        }else if (j==3){
            strcpy(quant[i].MonthlyReturn,token);
                quant[i].actualMonthlyReturn = atof(quant[i].MonthlyReturn);
            
        }
        token = strtok(NULL, ",");
    }
    i++;
    }
    
    
    for (int k = 0; k <i; k++) {
    printf("%s | %s | %.2f\n",
        quant[k].Date,
        quant[k].Asset,
        quant[k].actualMonthlyReturn
    );
}
    printf("Total records: %d\n", i);
    
    for (int k = 0; k < i; k++) {
if (strcmp(quant[k].Asset, "GlobalEquity") == 0) {
        sumEquity += quant[k].actualMonthlyReturn;
        countEquity++;
}    else if (strcmp(quant[k].Asset, "GovernmentBond") == 0) {
        sumBond += quant[k].actualMonthlyReturn;
        countBond++;
    }
    else if (strcmp(quant[k].Asset, "Gold") == 0) {
        sumGold += quant[k].actualMonthlyReturn;
        countGold++;
    }
}
    if (countEquity > 0){
    avgEquity=sumEquity/countEquity;}
    if (countBond > 0){
    avgBond=sumBond/countBond;}
    if (countGold > 0){
    avgGold=sumGold/countGold;}
    
    printf("Average Monthly Returns\n");
    printf("-----------------------\n");
    printf("Global Equity:  %.2f%%\n",avgEquity);
    printf("Government Bond:  %.2f%%\n",avgBond);
    printf("Gold:  %.2f%%\n",avgGold);
    
    
    float varianceEquity = 0;
    float varianceBond = 0;
    float varianceGold = 0;
    
        float SumvarianceEquity = 0;
    float SumvarianceBond = 0;
    float SumvarianceGold = 0;
    if (countEquity > 0 && countBond > 0 && countGold > 0) {
    for (int k = 0; k < i; k++) {
         if (strcmp(quant[k].Asset, "GlobalEquity") == 0) {
             varianceEquity=pow(quant[k].actualMonthlyReturn-avgEquity,2);
             SumvarianceEquity+=varianceEquity;
             }else if (strcmp(quant[k].Asset, "GovernmentBond") == 0){
                 varianceBond=pow(quant[k].actualMonthlyReturn-avgBond,2);
                 SumvarianceBond+=varianceBond;
             }else if (strcmp(quant[k].Asset, "Gold")==0){
                 varianceGold=pow(quant[k].actualMonthlyReturn-avgGold,2);
                 SumvarianceGold+=varianceGold;
             }
        }
        float obsEquity=SumvarianceEquity/countEquity;
        float obsBond=SumvarianceBond/countBond;
        float obsGold=SumvarianceGold/countGold;
        
        float stdEquity=sqrt(obsEquity);
        float stdBond=sqrt(obsBond);
        float stdGold=sqrt(obsGold);
        
        printf("\nMonthly Standard Deviation\n");
printf("--------------------------\n");
printf("Global Equity: %.2f%%\n", stdEquity);
printf("Government Bond: %.2f%%\n", stdBond);
printf("Gold: %.2f%%\n", stdGold);
    
    
    printf("Classified Risk:\n");
    printf("-----------------\n");
    printf("Global Equity: ");classifyRisk(stdEquity);
    printf("Government Bond: ");classifyRisk(stdBond);
    printf("Gold: ");classifyRisk(stdGold);
    
    float weightEquity = 0.50;
float weightBond = 0.30;
float weightGold = 0.20;


    float portfolioReturn=(weightEquity*avgEquity)+(weightBond*avgBond)+(weightGold*avgGold);
printf("\nPortfolio Analysis\n");
printf("------------------\n");
printf("Expected Monthly Portfolio Return: %.2f%%\n", portfolioReturn);
    
    float totalWeight = weightEquity + weightBond + weightGold;

printf("Total Allocation: %.0f%%\n", totalWeight * 100);
    float covarianceEquityBond = 0;
    float covarianceEquityGold = 0;
    float covarianceBondGold = 0;
for (int k = 0; k < i; k += 3) {

float deviationEquity;
float deviationBond;
float deviationGold;

deviationEquity = quant[k].actualMonthlyReturn - avgEquity;
deviationBond = quant[k+1].actualMonthlyReturn - avgBond;
deviationGold = quant[k+2].actualMonthlyReturn - avgGold;

covarianceEquityBond+=deviationEquity*deviationBond;
covarianceEquityGold+=deviationEquity*deviationGold;
covarianceBondGold+=deviationBond*deviationGold;

    // Equity is quant[k]
    // Bond is quant[k+1]
    // Gold is quant[k+2]
}
covarianceEquityBond /= countEquity;
covarianceEquityGold /= countEquity;
covarianceBondGold /= countEquity;

printf("\nCovariance Analysis\n");
printf("-------------------\n");
printf("Equity-Bond: %.4f\n", covarianceEquityBond);
printf("Equity-Gold: %.4f\n", covarianceEquityGold);
printf("Bond-Gold: %.4f\n", covarianceBondGold);


float portfolioVariance =
    pow(weightEquity, 2) * pow(stdEquity, 2) +
    pow(weightBond, 2) * pow(stdBond, 2) +
    pow(weightGold, 2) * pow(stdGold, 2);
    
    portfolioVariance += 2 * weightEquity * weightBond * covarianceEquityBond;

portfolioVariance += 2 * weightEquity * weightGold * covarianceEquityGold;

portfolioVariance += 2 * weightBond * weightGold * covarianceBondGold;

float portfolioStd = sqrt(portfolioVariance);

printf("Portfolio Standard Deviation: %.2f%%\n", portfolioStd);
printf("Portfolio Risk Classification: ");
classifyRisk(portfolioStd);

float initialInvestment = 100000000;
float monthlyRate = portfolioReturn / 100.0;
int years[] = {1, 3, 5, 10};

printf("\nInvestment Projections\n");
printf("----------------------\n");
for (int p = 0; p < 4; p++) {
    int months = years[p] * 12;

    float futureValue = initialInvestment * pow(1 + monthlyRate, months);

    printf("%d Years: Rp %.2f\n", years[p], futureValue);
    
    float profit = futureValue - initialInvestment;
    printf("%d Years Profit: Rp %.2f\n",years[p],profit);
}

FILE *report = fopen("investment_report.txt", "w");
if (report == NULL) {
    printf("Could not create report.\n");
    return 1;
}
fprintf(report, "====================================\n");
fprintf(report, "       RISK AND RETURN ANALYZER      \n");
fprintf(report, "====================================\n\n");

fprintf(report, "1. ASSET PERFORMANCE\n");
fprintf(report, "------------------------------------\n");
fprintf(report, "Global Equity Average Return: %.2f%%\n", avgEquity);
fprintf(report, "Government Bond Average Return: %.2f%%\n", avgBond);
fprintf(report, "Gold Average Return: %.2f%%\n\n", avgGold);

fprintf(report, "2. INDIVIDUAL ASSET RISK\n");
fprintf(report, "------------------------------------\n");
fprintf(report, "Global Equity Standard Deviation: %.2f%%\n", stdEquity);
fprintf(report, "Government Bond Standard Deviation: %.2f%%\n", stdBond);
fprintf(report, "Gold Standard Deviation: %.2f%%\n\n", stdGold);

fprintf(report, "3. PORTFOLIO ALLOCATION\n");
fprintf(report, "------------------------------------\n");
fprintf(report, "Global Equity: %.0f%%\n", weightEquity * 100);
fprintf(report, "Government Bond: %.0f%%\n", weightBond * 100);
fprintf(report, "Gold: %.0f%%\n", weightGold * 100);
fprintf(report, "Total Allocation: %.0f%%\n\n", totalWeight * 100);

fprintf(report, "4. PORTFOLIO ANALYSIS\n");
fprintf(report, "------------------------------------\n");
fprintf(report, "Expected Monthly Return: %.2f%%\n", portfolioReturn);
fprintf(report, "Portfolio Standard Deviation: %.2f%%\n", portfolioStd);

fprintf(report, "Portfolio Risk: ");
if (portfolioStd < 2) {
    fprintf(report, "Low Risk\n\n");
}
else if (portfolioStd < 5) {
    fprintf(report, "Moderate Risk\n\n");
}
else {
    fprintf(report, "High Risk\n\n");
}

fprintf(report, "5. COVARIANCE ANALYSIS\n");
fprintf(report, "------------------------------------\n");
fprintf(report, "Equity-Bond: %.4f\n", covarianceEquityBond);
fprintf(report, "Equity-Gold: %.4f\n", covarianceEquityGold);
fprintf(report, "Bond-Gold: %.4f\n\n", covarianceBondGold);

fprintf(report, "6. INVESTMENT PROJECTIONS\n");
fprintf(report, "------------------------------------\n");
fprintf(report, "Initial Investment: Rp %.2f\n", initialInvestment);
fprintf(report, "Assumed Monthly Return: %.4f%%\n\n", portfolioReturn);

for (int p = 0; p < 4; p++) {
    int months = years[p] * 12;

    double futureValue = initialInvestment * pow(1 + monthlyRate, months);
    double profit = futureValue - initialInvestment;

    fprintf(report, "%d Years:\n", years[p]);
    fprintf(report, "Future Value: Rp %.2f\n", futureValue);
    fprintf(report, "Profit: Rp %.2f\n\n", profit);
}

fprintf(report, "====================================\n");
fprintf(report, "             END OF REPORT          \n");
fprintf(report, "====================================\n");


fclose(report);
printf("\nReport successfully generated: investment_report.txt\n");
    }
    
    
    fclose(fp);

    
    return 0;
    
}