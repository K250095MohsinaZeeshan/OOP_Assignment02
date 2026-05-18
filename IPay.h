#ifndef IPAY_H
#define IPAY_H

/* Abstract Class 3: IPay
 Justification: Decouples payment processing from concrete details.
 Any new payment method (installment, bank transfer) only needs to
 implement these two methods */
 
class IPay {
public:
    virtual void processPayment() = 0; 
    virtual void displayPayment() = 0; 
    virtual ~IPay() {}
};

#endif
